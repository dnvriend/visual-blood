# TaktStudio — Composable Audio / DAW UI Demo for Visual Blood

Demonstrates **composable custom UI components** built in 100% pure Blood (`pkg/audio_ui`) and registered in Visual Blood's **Audio** palette category:

| Component | Role |
|---|---|
| `TTransportBar` | Play/Stop, 7-segment BPM readout, Swing, Banks `A–D`, Page `P1/P2`, `SEQ`/`WAVE` mode switch, Zoom, DJ Filter pill, Bar/Step clock |
| `TAudioTimeline` | Fixed left Track Control Panel (`M`/`S`/`LN`) + native `hscroll` horizontal scrollable canvas with Audacity-style symmetric peak waveforms (`WAVE`), polyrhythmic step pads (`SEQ`), ruler scrub, Shift+drag selection, and full-height vertical playhead line |
| `TStereoMeterScope` | Dual 38-segment stereo L/R VU peak meters with peak-hold + live 64-sample CRT oscilloscope |
| `TParamFaderDeck` | Interactive click & drag-scrub `SND`/`FX`/`BUS` + `STEP P-LOCKS` faders, bipolar center-zero tracks (`TUNE`, `PAN`, `FILTER`, `PITCH`, `DECAY`), and `[~SLD]` pill |
| `TKeyHintBar` | Live status readout + clickable keyboard shortcut legend chips |
| `TTaktWorkbench` | **Composite custom component** composing all 5 sub-components above + fuzzy `.flac` sample browser sheet (`L`) + keyboard shortcuts sheet (`?`) |

## Mouse & Keyboard Shortcuts

- **Playback & Navigation:** `Space` play/stop, `h/j/k/l` or Arrow keys move cursor, `R` rewind to bar 1
- **Sequencer & Audacity Timeline:** `g` switch `SEQ` ↔ `WAVE`, `z`/`Z` zoom timeline for horizontal scrolling, click/drag pads to paint steps, Shift+click pad to cycle velocity, click/drag ruler to scrub vertical playhead line, Shift+drag ruler/waveform to select loop region
- **Track & Step Locks:** `x`/`Enter` toggle step, `v` velocity, `S` 303 slide, `r` ratchet `1x..4x`, `0` clear p-locks, `1`–`8`/`m`/`s` mute/solo, `<`/`>` polyrhythm length (`1..32`), `e`/`E` Euclidean rhythm / rotate, `V` swap voice, `L` fuzzy `.flac` sample picker
- **FX & Performance:** `t` cycle `SND`/`FX`/`BUS`, `f`/`F` focus param, `+`/`-` or drag fader to scrub, `(`/`)`/`\` live DJ filter sweep / snap flat, `[`/`]` (`{`/`}`) BPM ±1 (±5), `,`/`.` swing ±2%, `A`–`D` switch bank, `?` help overlay, `q` quit
