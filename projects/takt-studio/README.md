# TaktStudio — Composable Audio / DAW Workbench for Visual Blood

Built 100% in pure Blood `0.0.28` using **13 atomic Audio UI components** grouped into **5 reusable `TFrame` sub-frames** inside **`TaktFrame`**, bound to one shared **`TAudioEngine`** (live macOS CoreAudio + 10-voice synth + multi-format audio loader + `.toml` persistence + lossless `.flac` bounce).

## Component Hierarchy (Visual `TFrame` Composition)

```text
TaktForm (Main Form · TAudioEngine + File Menu + Studio Menu)
└── TFrame: TaktFrame (vstack, full-bleed responsive fullscreen)
    ├── TFrame: TransportFrame (hstack)
    │   ├── TTransportPlay    — TAKT badge, PLAY/STOP, quick OPEN & SAVE project buttons
    │   ├── TBpmSwing         — 7-segment BPM readout, BPM -/+, Swing %
    │   ├── TBankPage         — Banks A/B/C/D + Page P1/P2
    │   ├── TViewModeZoom     — SEQ/WAVE switch, Timeline Zoom -/+, Live DJ Filter pill
    │   └── TBarClock         — Bar/Step clock, LIVE/IDLE, quick MUSIC import button
    ├── TFrame: TimelineFrame (hstack)
    │   ├── TTrackRail        — Fixed Track Control Panel (1..8, voice code, M, S, LN)
    │   └── TStepWaveCanvas   — Scrollable Step Grid (SEQ) / Audacity Peak Waveforms (WAVE) + Playhead
    ├── TFrame: MeterFrame (hstack)
    │   ├── TStereoVuMeter    — Dual segmented L/R stereo peak VU meter with peak-hold ticks
    │   └── TOscilloscope     — Live 64-sample CRT oscilloscope
    ├── TFrame: FaderFrame (hstack)
    │   ├── TTrackMixerDeck   — SND / FX / BUS track, send, and master performance faders
    │   └── TStepLockDeck     — Per-step P-LOCKS (Pitch, Decay, Prob, Ratchet), Velocity & [~SLD]
    └── TFrame: StatusFrame (vstack)
        ├── TStudioStatusBar  — Live status readout + active project file / dirty indicator
        └── TShortcutBar      — Clickable keyboard shortcut legend chips
```

## Features & Shortcuts

- **Project File Load / Save (`.toml`):** `File → New Project (⌘N)`, `Open Project… (⌘O / o)`, `Save Project (⌘S / w)`, `Save Project As… (⇧⌘S / W)`, `Export 4-Bar FLAC… (⌘E / b / B)`, plus `OPEN`/`SAVE` buttons in the transport bar.
- **Load Other Music & Samples:** `File → Load Audio / Music File… (⌘I / O / MUSIC button)` loads `.flac`, `.wav`, `.mp3`, `.m4a`, `.aiff`, `.caf`, or `.aac` onto any track, extracts real 128-bucket peak waveforms for `WAVE` view, and sustains long clips cleanly. `File → Choose Sample Folder…` or `L` opens the fuzzy audio library browser, and `Studio → Load Preset: …` switches between House, Breakbeat, Polyrhythm, Dub Techno, and Acid 303 grooves.
- **Full Screen & Dynamic Resizing:** Resizing the window or entering macOS Full Screen dynamically scales every atomic component (step pad rows, Audacity waveform lanes, VU meter bars, oscilloscope, fader tracks, and transport sections) edge-to-edge.
