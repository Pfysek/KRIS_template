//
// Created by Krzysztof on 01/10/2026.
//

#include "PresetManager.h"
#include "BinaryData.h"

PresetManager::PresetManager(juce::AudioProcessorValueTreeState& connectedApvts, const juce::String& folderName)
   : apvts(connectedApvts), m_folderName(folderName)
{
   getPresetListBinary();
   getPresetListXML();
}

void PresetManager::loadPresetBinary(const juce::String& presetName) {

   juce::ScopedValueSetter<bool> guard(isPresetLoading, true);

   juce::String exactBinaryName;

   auto it = presetToResourceMap.find(presetName);
   if (it == presetToResourceMap.end()) return;
   exactBinaryName = it->second;

   const char* resourceName = exactBinaryName.toRawUTF8();
   // 1. Get the raw XML text from memory
   int dataSize = 0;
   const char* rawData = BinaryData::getNamedResource(resourceName, dataSize);

   if (rawData == nullptr)
      return; // Resource not found

   // 2. Convert the raw memory block into a JUCE String, then parse it into XML
   juce::String xmlString(rawData, (size_t) dataSize);
   std::unique_ptr<juce::XmlElement> masterXml = juce::XmlDocument::parse(xmlString);

   // 3. The rest of the logic is identical to reading from a file
   if (masterXml != nullptr && masterXml->hasTagName("PresetBundle"))
   {
      // Extract your custom data
      juce::String loadedName = masterXml->getStringAttribute("Name");
      juce::String loadedCategory = masterXml->getStringAttribute("Category");

      // Find the nested APVTS XML element
      juce::String apvtsTagName = apvts.state.getType().toString();
      juce::XmlElement* apvtsXml = masterXml->getChildByName(apvtsTagName);

      if (apvtsXml != nullptr)
      {
         // Convert back to a ValueTree and update the plugin
         juce::ValueTree newTree = juce::ValueTree::fromXml(*apvtsXml);

         if (newTree.isValid())
         {
            apvts.replaceState(newTree);
         }
         m_presetName = presetName;
         editFlag = false;
      }
   }
}

void PresetManager::loadPresetXML(const juce::String& presetName) {

      juce::String legalFileName = juce::File::createLegalFileName(presetName.trim());

   juce::ScopedValueSetter<bool> guard(isPresetLoading, true);

      // 1. Locate the file exactly as before
      juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
      juce::File myAppFolder = documentsDir.getChildFile(m_folderName);
      juce::File xmlFile = myAppFolder.getChildFile(legalFileName + ".xml");

      if (! xmlFile.existsAsFile())
         return; // File doesn't exist, abort

      // 2. Parse the file into an XML element
      std::unique_ptr<juce::XmlElement> masterXml = juce::XmlDocument::parse(xmlFile);

      // 3. Check if parsing succeeded, and it's the correct root tag
      if (masterXml != nullptr && masterXml->hasTagName("PresetBundle"))
      {
         // 4. Extract your custom data
         juce::String loadedName = masterXml->getStringAttribute("Name");
         juce::String loadedCategory = masterXml->getStringAttribute("Category");

         // 5. Find the nested APVTS XML element.
         // The tag name matches whatever you named the ValueTree in the APVTS constructor.
         juce::String apvtsTagName = apvts.state.getType().toString();
         juce::XmlElement* apvtsXml = masterXml->getChildByName(apvtsTagName);

         if (apvtsXml != nullptr)
         {
            // 6. Convert the XML child back into a ValueTree
            juce::ValueTree newTree = juce::ValueTree::fromXml(*apvtsXml);

            // 7. Hand it back to the APVTS to instantly update all your plugin parameters
            if (newTree.isValid())
            {
               apvts.replaceState(newTree);
               m_presetName=presetName;
               editFlag = false;
            }
         }
      }
   }


void PresetManager::savePresetXML(const juce::String& presetName) {

   juce::String legalFileName = juce::File::createLegalFileName(presetName.trim());

   juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
   juce::File myAppFolder = documentsDir.getChildFile("LycheeVerb");
   myAppFolder.createDirectory();

   juce::File xmlFile = myAppFolder.getChildFile(legalFileName + ".xml");

   // 2. Create your master/root element
   juce::XmlElement masterXml("PresetBundle");

   // 3. Add your custom non-APVTS data
   masterXml.setAttribute("Name", presetName);
   masterXml.setAttribute("Category", "user");
   masterXml.setAttribute("Version", "1.0");

   // 4. Get the APVTS state
   std::unique_ptr<juce::XmlElement> apvtsXml = apvts.copyState().createXml();

   if (apvtsXml != nullptr)
   {
      // Use .release() because addChildElement expects a raw pointer
      // and takes over ownership of the memory
      masterXml.addChildElement(apvtsXml.release());
   }

   // 5. Save the combined master element to disk
   bool saveSucceed = masterXml.writeTo(xmlFile);

   if (!saveSucceed) {
      juce::Logger::writeToLog("XML preset save failed");
     return;
   }

   m_presetName=presetName;
   editFlag = false;
   getPresetListXML();
   if (reloadOnPresetSave)
      reloadOnPresetSave();
}





void PresetManager::getPresetListBinary() {

   allArray.clear(); shortArray.clear(); mediumArray.clear(); longArray.clear(); presetToResourceMap.clear();
   for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
   {
      const char* resourceName = BinaryData::namedResourceList[i];
      juce::String rawName = juce::String(resourceName);

      // Only process XML files
      if (rawName.endsWith("_xml"))
      {
         // 1. Get the raw XML text from memory
         int dataSize = 0;
         const char* rawData = BinaryData::getNamedResource(resourceName, dataSize);
         juce::String xmlString(rawData, (size_t) dataSize);

         // 2. Parse the text into an XML object
         std::unique_ptr<juce::XmlElement> masterXml = juce::XmlDocument::parse(xmlString);

         if (masterXml != nullptr && masterXml->hasTagName("PresetBundle"))
         {
            // 3. Extract your custom attributes
            juce::String presetName = masterXml->getStringAttribute("Name");
            juce::String category = masterXml->getStringAttribute("Category").toLowerCase();

            // 4. Always add the preset to the ALL array
            allArray.add(presetName);

            // 5. Route the preset into the correct specific array based on its category
            if (category == "short")
            {
               shortArray.add(presetName);
            }
            else if (category == "medium")
            {
               mediumArray.add(presetName);
            }
            else if (category == "long")
            {
               longArray.add(presetName);
            }

            presetToResourceMap[presetName] = rawName;
         }
      }
   }
}

void PresetManager::getPresetListXML() {

   juce::StringArray userPresetsCheck;

   // 1. Locate your app's custom folder
   juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
   juce::File myAppFolder = documentsDir.getChildFile("LycheeVerb");

   // 2. If the folder doesn't exist yet, just return the empty array
   if (! myAppFolder.exists()) {
      userArray = userPresetsCheck;
      return;
   }

   // 3. Find every file ending in .xml
   juce::Array<juce::File> xmlFiles = myAppFolder.findChildFiles(juce::File::findFiles, false, "*.xml");

   // 4. Extract the names and add them to the array
   for (const auto& file : xmlFiles)
   {
      juce::String name = file.getFileNameWithoutExtension();
      userPresetsCheck.add(name);
      if (!allArray.contains(name)) allArray.add(name);
   }

   userArray = userPresetsCheck;
}

void PresetManager::deletePreset(const juce::String& presetName) {

   juce::String legalFileName = juce::File::createLegalFileName(presetName.trim());

   juce::File documentsDir = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
   juce::File myAppFolder = documentsDir.getChildFile("LycheeVerb");
   juce::File xmlFile = myAppFolder.getChildFile(legalFileName + ".xml");

   // 2. Delete the file if it exists
   if (xmlFile.existsAsFile())
   {
      bool wasDeleted = xmlFile.deleteFile();

      // Optional: Log the result for debugging
      if (wasDeleted)
         juce::Logger::writeToLog("Deleted user preset: " + presetName);
      else
         juce::Logger::writeToLog("Failed to delete user preset: " + presetName);

   }

   getPresetListXML();
   if (reloadOnPresetSave)
      reloadOnPresetSave();
}

void PresetManager::loadPreset(const juce::String& presetName)
{
   if (presetToResourceMap.count(presetName) > 0)
   {
      loadPresetBinary(presetName);
      juce::Logger::writeToLog("Loaded binary preset: " + presetName);
   }
   else
   {
      loadPresetXML(presetName);
      juce::Logger::writeToLog("Loaded XML preset: " + presetName);
   }
}


