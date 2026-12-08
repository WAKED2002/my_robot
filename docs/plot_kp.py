import re
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

pattern = re.compile(r"\[(\d+\.\d+)\].*heading = (-?\d+\.\d+) deg")

for kp in ["1.0", "3.0", "8.0"]:
    times = []
    headings = []
    for line in open("/home/khalid/kp_logs/kp_" + kp + ".log"):
        m = pattern.search(line)
        if m:
            times.append(float(m.group(1)))
            headings.append(float(m.group(2)))
    t0 = times[0]
    times = [t - t0 for t in times]
    plt.plot(times, headings, label="Kp = " + kp)

plt.axhline(90, linestyle="--", color="gray")
plt.xlabel("time (s)")
plt.ylabel("heading (deg)")
plt.title("Heading P control: turn to 90 degrees")
plt.legend()
plt.grid(True)
plt.savefig("kp_plot.png", dpi=150)
print("saved kp_plot.png")
