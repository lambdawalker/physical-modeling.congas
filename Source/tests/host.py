#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.12,<3.13"
# dependencies = ["mido>=1.3,<2", "numpy>=1.26,<3", "pedalboard>=0.9.26,<1"]
# ///
"""Optional end-to-end test. Run with a path to the stereo Cuero.vst3."""
import sys
import mido
import numpy as np
from pedalboard import VST3Plugin

plugin = VST3Plugin(sys.argv[1])
def run(events, duration=.8):
    audio = plugin(events, duration, 48000, num_channels=2, buffer_size=256)
    assert np.isfinite(audio).all() and np.max(abs(audio)) < 1.0001
    return audio[0]

def hit(note=36, velocity=100):
    return mido.Message('note_on', note=note, velocity=velocity)

for index, target in enumerate([249,195,305,348,147,175,294,370,294,233,185,330,311,262,
                                208,220,156,415,219,264,388,173,158,148,185,231,275]):
    plugin._get_parameter("Drum 1 Profile").raw_value = index/26
    y = run([hit()])
    f = np.argmax(abs(np.fft.rfft(y[:7600]*np.hanning(7600), 48000)))
    print('Profile', index, f, 'Hz')
    assert abs(f-target) <= 5

hits = []
for i in range(15):
    x = run([mido.Message('control_change', control=26, value=int(np.ceil(128*i/15))),hit()])
    if i != 9:
        assert np.max(abs(x)) > .002
        assert all(np.max(np.abs(x-other)) > .003 for other in hits)
        hits.append(x)
    else:
        assert np.max(abs(x)) < .00001
phrase = run([hit(30)], 6)
assert np.max(abs(phrase[180000:201600])) > .002
print('VST3 host render passed')
