# AudacityStudio — Modular Multi-Track Audio Editor & DAW for Visual Blood

Built in pure Blood `0.0.28` by composing **7 atomic DAW visual controls** into **3 reusable `TFrame` sub-frames** inside **`DawRootFrame`**, powered by **4 standalone, independently reusable audio packages** (`visual_blood_audio_store`, `visual_blood_audio_dsp`, `visual_blood_audio_io`, and `visual_blood_daw_ui`) — zero Homebrew runtime dependencies, zero Swift/Objective-C in `pkg/` or `apps/`.

> Need a single drop-in widget instead of modular `TFrame` sub-frames? Drop `TAudacityWorkbench` onto any form to get the full responsive Audacity workbench in one control.

---

## Component Hierarchy (`TFrame` Visual Composition)

```text
AudacityForm (Main Form · TAudioProject + TAudioDspRack + TAudioIoEngine + TAudioRecorder
              + Native macOS TMainMenu: File, Edit, Effect, Generate, View)
└── TFrame: DawRootFrame (vstack, 1280×800 responsive fullscreen)
    ├── TFrame: DawTransportFrame (vstack, h=102)
    │   ├── TAudacityTransport  — |<, ▶, ⏸, ■, >|, ●, ↻, HH:MM:SS.mmm LCD, Edit Tools (F1–F5), Zoom, Ruler, Snap
    │   └── TDualLevelMeters    — Dual Stereo Playback & Recording dBFS meters (-60..0 dB) + Peak-Hold + Clip LED + Monitor
    ├── TFrame: DawTimelineFrame (hstack, h=498)
    │   ├── TTrackHeaderRail    — Track titles, Mute/Solo/Arm, Gain/Pan, WAVE/SPEC/SPLIT toggle, dB/Hz vertical scale
    │   └── TWaveformTimeline   — Multi-track min/max/RMS waveforms, STFT spectrograms, fades, envelopes, clips & labels
    └── TFrame: DawInspectorFrame (hstack, h=200)
        ├── TEffectRackPanel    — Real-time stereo insert chain with slot bypass, enable/disable & interactive parameter sliders
        ├── TSpectrumPlotter    — 64-bin live FFT spectrum analyzer with hover frequency/musical-note cursor readout
        └── TUndoHistoryPanel   — CoW snapshot undo/redo timeline with direct jump-to-checkpoint navigation
```

### Non-Visual Capability Components on `AudacityForm`

| ID | Component | Backing Package | Capabilities | Responsibility |
|---|---|---|---|---|
| `audio_project` | `TAudioProject` | `visual_blood_audio_store` | `[.Fs, .Clock, .Stdio]` *(pure APIs need `[]`)* | SQLite `.vba`/`.aup3`-style block store (`65,536`-sample blocks + 2-level mipmaps), 19 NLE edits, CoW undo/redo, crash-recovery journal, `.txt`/`.srt` labels |
| `audio_dsp_rack` | `TAudioDspRack` | `visual_blood_audio_dsp` | `[]` | Pure-Blood radix-2 FFT/IFFT, STFT spectrogram, 27 built-in effects, 6 generators, loudness/clip/silence analyzers, real-time `EffectRack` |
| `audio_io_engine` | `TAudioIoEngine` | `visual_blood_audio_io` | `[.Fs, .Env, .Scheduler]` | CoreAudio HAL device enum, full-duplex `AudioQueue` playback, Apple `ExtAudioFile` + pure-Blood FLAC streaming codecs, TPDF dither, `TransportMixer` |
| `audio_recorder` | `TAudioRecorder` | `visual_blood_audio_io` | `[.Fs, .Env, .Scheduler]` | Full-duplex macOS microphone capture (`CaptureDevice`) with lock-free peak tracking & live input monitoring |

---

## Keyboard Shortcuts

All Audacity-style transport, editing, zoom, and tool shortcuts are handled by `visual_blood_daw_ui.dispatch_daw_key`:

| Shortcut | Action |
|---|---|
| `Space` | Play / Stop transport |
| `P` | Pause / Resume playback or recording |
| `R` | Toggle Record at playhead |
| `L` | Toggle Loop playback |
| `M` / `S` | Toggle Mute / Solo on selected track |
| `1`–`5` or `F1`–`F5` | Switch Edit Tool: `Select` (`F1`), `Envelope` (`F2`), `Draw` (`F3`), `Zoom` (`F4`), `Multi` (`F5`) |
| `⌘I` | Split clip at playhead |
| `B` | Add label marker at playhead |
| `⌘Z` / `⇧⌘Z` | Undo / Redo CoW project snapshot |
| `⌘1` / `⌘2` / `⌘3` | Zoom In / Zoom Normal (`80 px/s`) / Zoom Out |
| `⌘F` | Fit entire project to window |
| `Trackpad Scroll` / `⌘+Scroll` / `Pinch` | Horizontal scroll & cursor-anchored timeline zoom |
| `Home` / `End` | Jump to project start (`00:00:00.000`) / project end |
| `←` / `→` (`⇧←` / `⇧→`) | Nudge playhead ±250 ms (±1,000 ms with Shift) |
| `↑` / `↓` | Select previous / next track |
| `Esc` | Clear active time selection |
| `⌘Q` | Quit application |

---

## Supported Import & Export Formats

Powered by `visual_blood_audio_io` (macOS Apple `ExtAudioFile` + pure-Blood `flac` encoder/decoder + deterministic `TpdfDither`) and `visual_blood_audio_store`:

| Format | Import (Decode) | Export (Encode) | Notes |
|---|:---:|:---:|---|
| **WAV** | Yes | Yes | 16-bit PCM, 24-bit PCM, 32-bit IEEE float (`Wav16`, `Wav24`, `Wav32f`) with TPDF dither on integer quantization |
| **FLAC** | Yes | Yes | Pure-Blood incremental 4,096-frame streaming encoder/decoder (`Flac16`, `Flac24`), zero external libraries |
| **AIFF / AIFC** | Yes | Yes | 16-bit, 24-bit PCM (`Aiff16`, `Aiff24`) and 32-bit float AIFC decode |
| **CAF** | Yes | Yes | Core Audio Format 16-bit, 24-bit, 32-bit float (`Caf16`, `Caf24`, `Caf32f`) |
| **M4A (AAC)** | Yes | Yes | Hardware-accelerated Apple `ExtAudioFile` AAC encode & decode (`M4aAac`) |
| **MP3 / ALAC** | Yes | — | Native streaming decode via Apple `ExtAudioFile` with automatic sample-rate & channel conversion |
| **Project (`.vba` / `.aup3`-style)** | Yes | Yes | Single-file SQLite 3 database (`blocks`, `project_meta`, `undo_snapshots`, `journal`) with crash recovery |
| **Labels (`.txt` / `.srt`)** | Yes | Yes | Audacity TSV labels (including `\` spectral frequency lines) & SubRip `.srt` subtitles |

---

## Built-In DSP Effects, Generators & Analyzers (`visual_blood_audio_dsp`)

All **27 DSP effects**, **6 signal generators**, **STFT spectrogram**, and **4 analyzers** run in 100% pure Blood with `caps: []`, zero `unsafe`, and zero dependencies:

- **Volume & Fades (6):** `Amplify`, `NormalizePeak`, `NormalizeLoudness` (ITU-R BS.1770 K-weighted LUFS), `RemoveDcOffset`, `FadeIn`, `FadeOut` (6 Audacity 4.1 fade curves)
- **EQ & Filters (7):** `LowPass`, `HighPass`, `BandPass`, `Notch` (7 RBJ biquad modes), `BassTreble`, `GraphicEq` (10-band ISO: 31 Hz – 16 kHz), `FilterCurveEq` (75% overlap-add FFT)
- **Dynamics (3):** `Compressor` (soft knee, attack/release/makeup), `Limiter` (hard/soft lookahead), `NoiseGate` (attack/hold/release)
- **Restoration (3):** `NoiseReduction` (2-pass STFT overlap-add noise profile capture + temporal/frequency smoothing), `ClickRemoval`, `TruncateSilence`
- **Pitch, Time & Utility (4):** `Invert`, `Reverse`, `ChangeSpeed` (4-point cubic Hermite), `ChangeTempo` (pitch-preserving WSOLA)
- **Delay, Reverb & Modulation (4):** `Echo`, `Reverb` (stereo Schroeder/Freeverb), `Distortion` (4 clipping/waveshaping curves), `Phaser` (multi-stage all-pass LFO)
- **Signal Generators (6):** `generate_tone` (Sine/Square/Saw/Triangle), `generate_chirp`, `generate_noise` (White/Pink/Brown), `generate_silence`, `generate_dtmf`, `generate_click_track`
- **Analyzers & Spectrogram:** `compute_spectrum_plot` (Rectangular/Hann/Hamming/Blackman/BlackmanHarris/Gaussian windows), `compute_spectrogram` (Linear/Log/Mel scales; `Roseus`, `Classic`, `Grayscale` palettes), `measure_stats` (peak, RMS, DC offset, clipped count, LUFS), `find_clipping`, `find_silences`

---

## Reusing Individual Packages in Other Blood Projects

Every layer of AudacityStudio lives in its own standalone, zero-circular-dependency Blood package under `pkg/`. You can import **any single package** into a CLI tool, audio server, podcast processor, or another GUI app without pulling in Visual Blood's IDE or the other audio layers.

### 1. Pure-Blood DSP Only (`visual_blood_audio_dsp`, `caps: []`)

Ideal for offline mastering CLIs, podcast loudness normalizers, FFT/spectrogram generators, or embedded audio servers — **zero capabilities, zero dependencies, zero FFI**:

```blood
Package {
    name: "my_mastering_cli"
    version: "0.1.0"
    src: "src"
    caps: [.Fs]
    deps: [
        Dep {
            name: "visual_blood_audio_dsp",
            source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/audio_dsp"),
            caps: []
        }
    ]
}
```

### 2. SQLite NLE Project, Mipmaps & Undo Store (`visual_blood_audio_store`)

Ideal for non-linear editors, voice-memo libraries, or headless timeline automation (19 NLE operations, 2-level peak mipmaps, CoW undo/redo, SQLite crash-recovery journal):

```blood
Package {
    name: "my_podcast_editor"
    version: "0.1.0"
    src: "src"
    caps: [.Fs, .Clock, .Stdio]
    deps: [
        Dep {
            name: "visual_blood_audio_store",
            source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/audio_store"),
            caps: [.Fs, .Clock, .Stdio]
        }
    ]
}
```

### 3. macOS CoreAudio Playback, Capture & Streaming Codecs (`visual_blood_audio_io`)

Ideal for any macOS audio player, recorder, transcoder (WAV/FLAC/AIFF/CAF/M4A/MP3), or live mixer — includes `Mock`/`Null` stream backends for headless CI tests:

```blood
Package {
    name: "my_audio_recorder"
    version: "0.1.0"
    src: "src"
    caps: [.Fs, .Env, .Scheduler]
    deps: [
        Dep {
            name: "visual_blood_audio_io",
            source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/audio_io"),
            caps: [.Fs, .Env, .Scheduler]
        }
    ]
}
```

### 4. Pure-Blood DAW UI Renderers & Interaction Engine (`visual_blood_daw_ui`, `caps: []`)

Ideal for embedding waveform timelines, spectrograms, dBFS meters, or FFT spectrum plotters into any `blood-swift-kit` (`BSKDrawView`) or JSON canvas host — **zero capabilities, zero dependencies**:

```blood
Package {
    name: "my_waveform_viewer"
    version: "0.1.0"
    src: "src"
    caps: []
    deps: [
        Dep {
            name: "visual_blood_daw_ui",
            source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/daw_ui"),
            caps: []
        }
    ]
}
```

---

## Quick Launch

```sh
# Open in Visual Blood IDE (File -> Open Project -> projects/audacity-studio/app.vbf.json)
make run-gui

# Or inspect / drive live over MCP
./dist/visual-blood mcp projects/audacity-studio/app.vbf.json
```
