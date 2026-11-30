import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

# locate the CSV next to this script
BASE_DIR = Path(__file__).resolve().parent
csv_path = BASE_DIR / "filter_output_1.csv"
df = pd.read_csv(csv_path)

plt.plot(df["time_ms"], df["input"],  label="input")
plt.plot(df["time_ms"], df["output"], label="output (filtered)", linewidth=2)
plt.xlabel("Time (ms)")
plt.ylabel("Amplitude")
plt.title("First-order low-pass filter")
plt.suptitle("Mixed signal = 0.7*sin(500 Hz) + 0.3*sin(6000 Hz)  |  cutoff = 1 kHz, fs = 44.1 kHz")
plt.legend()
plt.grid(True, alpha=0.3)
plt.tight_layout()
# plt.savefig("filter_output.png", dpi=500)
plt.show()