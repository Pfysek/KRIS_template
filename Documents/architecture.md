## Reverb Architecture Description

To be made in the future...

### Architectural changes

#### 1 All Pass Interpolation

I noticed that when the modulation is on, the reverb
gets slightly darker. I figured this should not happen and
also that this is the fault of linear interpolation.
To be true, linear interpolation is also the cheapest
interpolation, and the darkening effect is sometimes tolerated
in reverb effects. However, I am not sure if I am not sure if it is
the right design choice.

Coming from this perspective, I will compare these two types of interpolation and
also benchmark the algorithm to see how big of an impact this change has :).

I decided to try the third order Lagrange interpolation. However, this is
the benchmark before any changes:

``` text
----------------------------------------------------------------------
Benchmark                            Time             CPU   Iterations
----------------------------------------------------------------------
BM_LycheeVerbProcessor/64        0.015 ms        0.015 ms        46984
BM_LycheeVerbProcessor/128       0.029 ms        0.029 ms        23941
BM_LycheeVerbProcessor/256       0.058 ms        0.058 ms        12071
BM_LycheeVerbProcessor/512       0.115 ms        0.115 ms         6155
BM_LycheeVerbProcessor/1024      0.226 ms        0.225 ms         3112
```

After implementing the lagrange interpolation, this is the benchmark.

``` text
----------------------------------------------------------------------
Benchmark                            Time             CPU   Iterations
----------------------------------------------------------------------
BM_LycheeVerbProcessor/64        0.016 ms        0.016 ms        43746
BM_LycheeVerbProcessor/128       0.032 ms        0.032 ms        22163
BM_LycheeVerbProcessor/256       0.063 ms        0.063 ms        11280
BM_LycheeVerbProcessor/512       0.125 ms        0.124 ms         5664
BM_LycheeVerbProcessor/1024      0.244 ms        0.242 ms         2898
```

We can easily notice that the change is around 6–8%, which is pretty significant,
however, expected. Since there is still a lot of headroom, this should not be a big problem.
Additionally, according to my auditory experience, it sounds better.

#### 2 State Reset on Sample Rate Change

During testing, I noticed that state reset during sample rate changes did not work correctly in some cases.
Specifically, `std::vector::resize()` does not necessarily clear the existing content if the new size is the same as the
old one, leading to potential "garbage" or clicks when the sample rate was changed without a full re-instantiation.

To fix this, I added explicit `vector.clear()` calls before every `vector.resize()` in all DSP classes coupled with
`ReverbTail` (including `EarlyReflections`, `CombFilter`, `AllPassFilter`, and `NestedAllPass`). This ensures that the
internal buffers are properly re-initialized to a clean state during the `dspPrepare` or `prepare` calls, providing a
seamless transition when the host changes the sample rate.