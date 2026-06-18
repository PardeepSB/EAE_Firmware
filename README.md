# EAE_Firmware Submission

Closed-loop cooling system simulation.

This software was written following Google C++ Style Guide
You can compile the executable using build.cmd

## Instructions (cmd prompt)
From the `EAE_Firmware` folder, run the following:

### Build & Run

..\EAE_Firmware> ```.\.scripts\build.cmd [setpoint]```

## AI usage:

1. I was having troubles compiling my code on my device (had to do with MSYS2 environmental variable issues), resulting in me using AI to determine:
```cmake -G "Unix Makefiles" -DCMAKE_CXX_COMPILER=g++ "%ROOT%"```
for my build.cmd file

2. Within test_canbus.cpp, I was not sure how to capture Stdout (I am not familiar with that library), and that was a usecase of AI. Specifically:
    - testing::internal::CaptureStdout();
    - testing::internal::GetCapturedStdout(); 

3. Had issues with target_link_libraries trying to compile and run my Gtest directory, used AI to detemine "GTest::gtest_main"
