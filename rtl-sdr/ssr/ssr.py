import numpy as np
from rtlsdr import RtlSdr
from scipy.signal import find_peaks
import binascii

# Constants
SAMPLE_RATE = 2_000_000  # 2 MHz
CENTER_FREQ = 1090e6     # 1090 MHz
GAIN = 'auto'
MODE_S_MSG_BITS = 112
MSG_US = MODE_S_MSG_BITS * 1.0  # 1 µs per bit
SAMPLES_PER_BIT = int(SAMPLE_RATE / 1e6)  # e.g., 2 samples/µs
MSG_LEN_SAMPLES = SAMPLES_PER_BIT * MODE_S_MSG_BITS

def magnitude(samples):
    """Convert IQ samples to signal magnitude."""
    return np.abs(samples)

def detect_pulses(mag, threshold=0.4):
    """Detect peaks in signal magnitude corresponding to Mode-S pulses."""
    peaks, _ = find_peaks(mag, height=threshold, distance=SAMPLES_PER_BIT//2)
    return peaks

def ppm_demodulate(mag):
    """Basic Pulse-Position demodulation."""
    bits = []
    for i in range(0, len(mag) - SAMPLES_PER_BIT, SAMPLES_PER_BIT):
        first_half = np.mean(mag[i:i+SAMPLES_PER_BIT//2])
        second_half = np.mean(mag[i+SAMPLES_PER_BIT//2:i+SAMPLES_PER_BIT])
        bit = 1 if second_half > first_half else 0
        bits.append(bit)
    return bits

def bits_to_hex(bits):
    """Convert bit array to hex string."""
    bits = bits[:MODE_S_MSG_BITS]
    bitstr = ''.join(str(b) for b in bits)
    hex_str = '{:0x}'.format(int(bitstr, 2)).zfill(28).upper()
    return hex_str

# Setup SDR
sdr = RtlSdr()
sdr.sample_rate = SAMPLE_RATE
sdr.center_freq = CENTER_FREQ
sdr.gain = GAIN

print("Listening for Mode-S messages...")

try:
    while True:
        samples = sdr.read_samples(256*1024)
        mag = magnitude(samples)

        # Detect pulse preambles
        pulses = detect_pulses(mag, threshold=0.4)

        for peak in pulses:
            # Assume this is a preamble; try extracting a full message
            start = peak
            end = start + MSG_LEN_SAMPLES
            if end > len(mag):
                continue

            snippet = mag[start:end]
            bits = ppm_demodulate(snippet)

            if len(bits) >= MODE_S_MSG_BITS:
                hex_msg = bits_to_hex(bits)

                # Optional: Add CRC/parity checks here
                print(f"Detected message: {hex_msg}")

except KeyboardInterrupt:
    print("Stopping...")

finally:
    sdr.close()
