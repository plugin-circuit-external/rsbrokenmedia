# RS Broken Media

A WCLAP port of [RS Broken Media](https://github.com/reillypascal/RSBrokenMedia) 0.3.1 by Reilly Spitzfaden (GPL-3.0, commit 5962465 of
2024-10-19). It is not an official build.

Build: `scripts/build-port.sh ../rsbrokenmedia` in `circuit-forge`. The original has a Projucer file only, `wclap/CMakeLists.txt` stands for it here.

## What was changed

- Sync follows its parameter. In the original only a click on the button in the open editor switches it, so a saved project plays unsynced.
- Opening the editor keeps the clock rate. The original sets it back when Sync is on.
- Nothing is allocated or locked while it plays: both distortions, both codecs and the downsampling filters exist from the start.
- A reset by the host clears the buffer and the codecs. Input that isn't a number counts as silence, and input is limited to ±100 (+40 dBFS).
- The μ-law codec is written anew, because its tables carried no licence. It gives the same for every 16-bit value but -32768.
- Menus open above their box. They would lie over it and be cut off at the window's edge.
- Unused modulators whose origin isn't clear are removed.

The sound is identical to the bit with the original in 145 settings (both built with JUCE 8 and given the same random numbers).
`module.wasm` differs by -91 dB or less, except with the GSM codec: there a rounding difference of the input can change a whole frame, as in the
original.

## As in the original

- What happens at a pulse is random, so no two runs are the same.
- Random loops start again with each block, and the bit crusher holds its samples within one: the sound depends on the host's block size.
- The codecs run at the host's rate divided by the downsampling, not at the 8 kHz of a phone.

Not tested: the page in a native host, long sessions, touch.
