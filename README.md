# MIDIResonator
MIDIResonator is a resonating filter where the frequencies of the filter peaks are controlled by the midi pitch. 

Inspired by Kaija Saariaho. 

![Example image of the plugin](./PluginExample.png)

**Band Boost/Cut:** Controls in dB the amount the filter will boost or cut the fundamental frequency of the MIDI note.

**Q factor:** Controls wide the filter bands are. The higher the Q, the tighter the band.

**Overtone Bands:** The number of overtones added on top of the fundamental frequency. Can be all harmonics (like a sawtooth wave), or just odd harmonics (like a square or triangle wave).

**Overtone Level:** Controls the relative boost/cut of the upper overtones. 

**Velocity Track:** Controls the effect of velocity on the boost/cut.

**Attack:** Controls the length of the initial attack of the MIDI note on.

**Max Polyphony:** Controls how many MIDI notes are allowed on at any given time.

**Tuning:** Controls the tuning, in cents, of the base frequencies.

**Gain:** Controls the overall gain of the signal.

**Max Volume:** Controls the volume ceiling. If the signal gets above that level, it will start hard clipping.