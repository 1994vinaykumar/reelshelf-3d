"""Wayfinder. Original 120 BPM stereo cue and scene sounds, generated without samples."""

import wave
import numpy as np
from scipy.signal import butter, sosfilt

sr = 48000
rng = np.random.default_rng(38)
bus = np.zeros((sr * 30, 2))
fx = np.zeros_like(bus)
p = 2 * np.pi


def axis(seconds):
    return np.arange(round(seconds * sr)) / sr


def add(at, x, pan=0, wet=0):
    i = round(at * sr)
    n = min(len(bus) - i, len(x))
    if n <= 0:
        return
    x = x[:n].copy()
    ramp = min(n // 2, 150)
    x[:ramp] *= np.linspace(0, 1, ramp)
    x[-ramp:] *= np.linspace(1, 0, ramp)
    v = x[:, None] * np.sqrt([1 - pan, 1 + pan])
    bus[i : i + n] += v
    fx[i : i + n] += v * wet


def noise(t, lo, hi):
    x = sosfilt(
        butter(2, [lo, hi], fs=sr, btype="bandpass", output="sos"),
        rng.normal(size=len(t)),
    )
    return x / np.std(x)


def sine(note, t):
    return np.sin(p * 440 * 2 ** ((note - 69) / 12) * t)


def mallet(at, note, g=0.12, pan=0, length=0.75):
    t = axis(length)
    tone = (
        sine(note, t)
        + 0.37 * sine(note + 12, t) * np.exp(-14 * t)
        + 0.16 * sine(note + 24.07, t) * np.exp(-23 * t)
    )
    add(at, g * tone * (1 - np.exp(-360 * t)) * np.exp(-4.2 * t / length), pan, 0.37)


def pad(at, notes, g):
    t = axis(2.45)
    for k, n in enumerate(notes):
        tone = sine(n + 0.038, t) + sine(n - 0.048, t) + 0.31 * sine(n + 12, t)
        add(
            at,
            g
            * tone
            * (1 - np.exp(-8 * t))
            * np.exp(-t * 0.49)
            * np.clip((2.45 - t) * 2.4, 0, 1),
            -0.68 + k * 0.42,
            0.32,
        )


def kick(at, g=1):
    t = axis(0.37)
    y = np.sin(p * (49 * t + 2.6 * (1 - np.exp(-54 * t)))) * np.exp(-10 * t)
    add(at, g * (0.55 * y + 0.045 * noise(t, 800, 2600) * np.exp(-108 * t)))


def snap(at):
    t = axis(0.21)
    env = sum(np.exp(-35 * np.abs(t - i)) for i in (0, 0.012, 0.024))
    add(
        at,
        0.056 * noise(t, 980, 8200) * env + 0.118 * sine(54, t) * np.exp(-23 * t),
        0.1,
        0.16,
    )


def bass(at, n, duration, g):
    t = axis(duration)
    env = np.minimum(1, t / 0.012) * np.minimum(1, (duration - t) / 0.055)
    add(
        at,
        g
        * (sine(n, t) + 0.32 * sine(n + 12, t) + 0.16 * sine(n + 19, t))
        * env
        * np.exp(-1.9 * t),
    )


def whoosh(at, dur, power):
    t = axis(dur)
    e = np.exp(-np.abs(t / dur - 0.69) * 6.8)
    add(at, power * e * (noise(t, 110, 1450) + 0.32 * noise(t, 2900, 7900)), 0.23, 0.29)
    add(at, power * e * np.sin(p * (95 * t + 520 * t * t / dur)), -0.4, 0.28)


chords = [
    (38, [50, 57, 61, 66]),
    (33, [52, 57, 61, 64]),
    (35, [54, 57, 62, 66]),
    (31, [50, 55, 59, 62]),
]
sequence = [0, 3, 0, 1, 2, 3, 1, 2, 3, 0, 1, 2, 3, 0, 0]
theme = [
    [(0, 74), (0.5, 78), (0.75, 81), (1.25, 78), (1.5, 76)],
    [(0, 73), (0.5, 76), (0.75, 81), (1.25, 83), (1.5, 81)],
    [(0, 71), (0.5, 74), (0.75, 78), (1.25, 81), (1.5, 78)],
    [(0, 67), (0.5, 71), (0.75, 74), (1.25, 78), (1.5, 76)],
]
for bar, index in enumerate(sequence):
    at = 2 * bar
    root, ch = chords[index]
    pad(at, ch, 0.027 if bar < 14 else 0.018)
    flying = bar in (7, 8)
    if 2 <= bar <= 12 and not flying:
        for step in (0, 1, 2, 3):
            kick(at + step * 0.5, 0.8 if bar >= 11 else 1)
            if step % 2:
                snap(at + step * 0.5)
        for step in range(8):
            t = axis(0.13)
            add(
                at + 0.25 * step,
                0.026 * noise(t, 6400, 15000) * np.exp(-t * (42 if step % 2 else 78)),
                0.43 * (-1) ** step,
            )
        for off, shift, length in [
            (0.035, 0, 0.39),
            (0.51, 0, 0.18),
            (0.76, 12, 0.19),
            (1.055, 0, 0.4),
            (1.54, 7, 0.27),
        ]:
            bass(at + off, root + shift, length, 0.23)
    elif bar < 14:
        bass(at, root, 1.65, 0.18)
        if flying or bar == 13:
            kick(at, 0.94)
    if bar < 11:
        for j, (offset, note) in enumerate(theme[index]):
            if bar == 0 and j == 4:
                continue
            mallet(
                at + offset,
                note,
                0.123 if not flying else 0.103,
                (-1) ** j * 0.2,
                1.46 if flying else 0.82,
            )
        if 2 <= bar <= 10:
            for j, n in enumerate([0, 1, 2, 1, 3, 1, 2, 3]):
                mallet(at + 0.25 * j + 0.123, ch[n] + 12, 0.044, (-1) ** j * 0.57, 0.48)

# Woodland chirps and two different footstep surfaces
for at in (0.2, 0.39, 2.34, 2.55, 5.41):
    t = axis(0.16)
    add(
        at,
        0.026
        * np.sin(p * (1550 * t + 520 * t * t / 0.16))
        * np.sin(np.pi * t / 0.16) ** 2,
        -0.58,
        0.24,
    )
for i in range(56):
    at = 4 + i / 6
    t = axis(0.073)
    step = 0.033 * noise(t, 220, 1900) + (0.089 if at > 8 else 0.05) * sine(
        54 + 3 * (i % 2), t
    )
    add(at, step * np.exp(-t * 49), 0.16 * (-1) ** i, 0.1)
for at in [3.54, 7.38, 13.37, 21.51, 25.63]:
    whoosh(at, (0.9 if at in [7.38, 13.37] else 0.66), 0.116 if at < 22 else 0.07)
for at in (8, 14, 22, 26):
    t = axis(1.32)
    add(at, 0.18 * np.sin(p * (50 * t - 11 * t * t)) * np.exp(-2.85 * t), 0, 0.3)
    add(at, 0.046 * noise(t, 4600, 14500) * np.exp(-4.6 * t), -0.32, 0.25)
# A small swell under the dock, a pair of passing ships
t = axis(5.8)
add(8, 0.021 * noise(t, 310, 4200) * np.sin(t * 2.3) ** 2, 0.5, 0.12)
for at, pan in [(16.9, -0.62), (17.18, 0.58)]:
    t = axis(1.38)
    tone = np.sin(p * (194 * t - 51 * t * t)) + 0.48 * np.sin(
        p * (325 * t - 95 * t * t)
    )
    add(
        at,
        0.059 * (tone + noise(t, 65, 780)) * np.sin(t * np.pi / 1.38) ** 3,
        pan,
        0.25,
    )
for i, n in enumerate([62, 66, 69, 74]):
    mallet(22 + i, n, 0.186, -0.21, 0.88)
    mallet(22 + i + 0.126, n + 12, 0.098, 0.31, 0.74)
for offset, n in [
    (0, 62),
    (0.125, 69),
    (0.25, 74),
    (0.5, 78),
    (1.25, 76),
    (1.5, 73),
    (2, 74),
]:
    mallet(26 + offset, n, 0.158, 0.09, 1.55)
bass(28, 38, 1.85, 0.22)
for k in range(1, 7):
    d = round(sr * 0.1875 * k)
    bus[d:] += fx[:-d, :: (-1 if k % 2 else 1)] * 0.51 ** (k - 1)
bus *= np.clip((30 - axis(30)) / 0.83, 0, 1)[:, None]
bus = 0.89 * np.tanh(bus * 1.45)
with wave.open("score.wav", "wb") as audio:
    audio.setparams((2, 2, sr, len(bus), "NONE", ""))
    audio.writeframes((bus * 32767).astype("<i2").tobytes())
