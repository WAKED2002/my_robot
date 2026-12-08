# PID in my own words

- **P**: how big is the error now
- **I**: how long has the error been there (it adds up the error over time)
- **D**: how fast is the error changing

# What I tested

- **P only, Kp = 1, 3, 8:** no overshoot. A bigger Kp is faster near the target. Far from the target, the speed limit (`max_turn`) decides the speed.

  ![Kp comparison](kp_plot.png)

- **Robot with drag (`pid6.cpp`):** P alone stops 0.2 short of the target. Adding I (`ki = 0.5`) removes the leftover error.
- **D:** only helps when the robot has weight or lag. With an instant robot it made things worse.
