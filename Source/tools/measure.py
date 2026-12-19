#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.12,<3.13"
# dependencies = ["av>=14", "numpy>=1.26,<3", "scipy>=1.11,<2"]
# ///
"""Measure open tones from the built engine. Requires NumPy and SciPy.

Optional file arguments measure isolated attacks in a local audio file with PyAV.
The source files stay on disk. No audio is copied into the project.
"""
from pathlib import Path
import subprocess
import sys
import numpy as np
from scipy.signal import find_peaks


def engine(profile):
    exe = Path(__file__).resolve().parents[1] / 'build/render'
    out = subprocess.check_output([exe, '55000', str(profile), 'dry'], input=b'0 144 36 100\n')
    x = np.frombuffer(out, '<f4')[::2]
    db = 10*np.log10(np.mean(x[:480*36].reshape(-1,480)**2, axis=1)+1e-14)
    slope = np.polyfit(np.arange(3,len(db))*.01,db[3:],1)[0]
    spectrum = abs(np.fft.rfft(x[:8160]*np.hanning(8160),48000))
    return spectrum.argmax(), -60/slope


def hits(y):
    # Novelty over 20 ms windows with 5 ms hops. Avoid overlap between attacks.
    a = np.lib.stride_tricks.sliding_window_view(y,480)[::120]
    m = np.sqrt(np.abs(np.fft.rfft(a*np.hanning(480))))
    novelty = np.maximum(0,m[2:]-m[:-2]).sum(1)
    loc = find_peaks(novelty, distance=17, prominence=np.percentile(novelty,93)*.43)[0]+2
    threshold = np.quantile(abs(y[::256]),.99)*.18
    for i,j in zip(loc,np.r_[loc[1:],len(a)]):
        if j-i<=34:
            continue
        x = y[i*120:min(i*120+9600,j*120-360)]
        if np.max(abs(x))<threshold:
            continue
        z = x[480:4320]
        w = abs(np.fft.rfft(z*np.hanning(len(z)),24000))
        pk = find_peaks(w[65:1700],distance=22)[0]+65
        if len(pk)<3 or w.max()<.4*np.max(abs(np.fft.rfft(x[:1440]*np.hanning(1440)))):
            continue
        f = pk[np.argmax(w[pk])]
        if not 92<=f<=540 or w[f]<np.percentile(w[65:1550],60)*4:
            continue
        db = 10*np.log10(np.mean(x[:len(x)//240*240].reshape(-1,240)**2,axis=1)+1e-14)
        t = np.arange(3,len(db))*.01
        slope,offset = np.polyfit(t,db[3:],1)
        if -470<slope<-40 and np.std(db[3:]-t*slope-offset)<4:
            yield i/200,int(f),-60/slope


def reference(path):
    import av
    resampler = av.AudioResampler(format='fltp',layout='mono',rate=24000)
    with av.open(path) as src:
        mono = np.concatenate([part.to_ndarray().ravel() for frame in src.decode(audio=0)
                               for part in resampler.resample(frame)])
    print('file,onset_s,peak_hz,extrapolated_t60_s')
    for t,f,decay in hits(mono):
        print(f'"{Path(path).name}",{t:.3f},{f},{decay:.3f}')


if __name__ == '__main__':
    if len(sys.argv)>1:
        for path in sys.argv[1:]:
            reference(path)
    else:
        print('profile,target_hz,render_hz,render_t60_s')
        for i,f in enumerate([219,264,388,173,158,148,185,231,275],18):
            peak,decay = engine(i)
            print(f'{i},{f},{peak},{decay:.3f}')
            assert abs(peak-f)<=3 and .3<decay<1.6
