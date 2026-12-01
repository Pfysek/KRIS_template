
### Benchmark and Optimization Choices

Before I started profiling, I decided to test the whole plugin time I used Google benchmark.

In the initial Test I tested the whole Plugin Processor Class, with different sizes of buffer at 48 khz.
The Initial Results on MacBook Pro M4 with 16GB RAM looked like this:

```text

Benchmarked at **48 kHz** with **oversampling enabled**.

| Buffer Size | Processing Time | Real-Time Budget | CPU Usage |
|------------:|----------------:|-----------------:|----------:|
| 64          | 0.018 ms        | 1.333 ms         | ~1.35%    |
| 128         | 0.037 ms        | 2.667 ms         | ~1.39%    |
| 256         | 0.074 ms        | 5.333 ms         | ~1.39%    |
| 512         | 0.143 ms        | 10.667 ms        | ~1.34%    |
| 1024        | 0.285 ms        | 21.333 ms        | ~1.34%    |

**Observations:**
- Processing time scales approximately **linearly with buffer size**.
- CPU usage remains consistently around **1.3–1.4% of the available real-time processing budget**.
- The benchmark measures the **entire Lychee Verb processor**, including its oversampling stages.
- Results were obtained using a **Release build**, making them representative of optimized runtime performance rather than Debug performance.
```

AAfter the benchmark, I decided not to optimize the algorithm further, as the results were already within a reasonable range.

The profiler showed that most of the CPU time is spent in the overdrive/oversampling stages and the reverb tail, with modulation being one of the more significant contributors. This makes sense, as the modulation function is called repeatedly across multiple components of the reverb, including the all-pass filters and comb filters.