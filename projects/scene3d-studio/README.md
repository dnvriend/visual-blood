# Scene3DStudio — Composable 3D Blocking & Timeline Workbench for Visual Blood

Built in pure Blood `0.0.28` using Visual Blood's series-agnostic **`visual_blood_scene3d`** (`pkg/scene3d`, `caps: []`) and **`visual_blood_timeline_ui`** (`pkg/timeline_ui`, `caps: []`) packages over **BloodSwiftKit `v0.10.3`** (retained Metal 3 `MTKView` + native `AVAudioPlayer` audio sync).

## Component Hierarchy (`TFrame` Composition)

```text
DirectorForm (Main Form · TScene3DDirector + TAudioTimelineSync + File/Camera Menus)
└── TFrame: StudioWorkbenchFrame (vstack)
    ├── TFrame: ViewportRowFrame (hsplit)
    │   ├── TAssetBrowser3D — Searchable .glb asset & procedural preset bin
    │   └── TViewport3D     — Retained Metal 3 MTKView (4x MSAA, r32Uint GPU Pick ID,
    │                         Orbit / Shift+Drag Pan / Option+Drag & Shift+Scroll Dolly,
    │                         RGB Translate + Rotate-Y Ring gizmos, Free / Active Cut camera)
    └── TTimeline           — After Effects-grade multi-track keyframe, span & marker timeline
                              (sticky Time Ruler, pinned Camera Cuts & Dialogue rows,
                               ruler-only scrubbing, diamond keyframes, scrollbars)
```

## Standalone Package Reuse

Both packages are strictly pure Blood (`caps: []`) with zero circular dependencies (`visual_blood_timeline_ui` has zero 3D or audio dependencies and can be used standalone for After Effects compositors, NLEs, or animation tools):

```blood
Package {
    name: "my_3d_app"
    version: "0.1.0"
    src: "src"
    caps: [.Fs, .Clock]
    deps: [
        // Timeline-only apps need only visual_blood_timeline_ui:
        Dep { name: "visual_blood_timeline_ui", source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/timeline_ui"), caps: [] }
        // 3D viewers & directors add visual_blood_scene3d:
        Dep { name: "visual_blood_scene3d",     source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/scene3d"),     caps: [] }
    ]
}
```

## Features & Controls

- **Viewport Camera (`TViewport3D` + `visual_blood_scene3d.CameraController`):**
  - Left-drag background: **Orbit** around target
  - `Shift+Drag`: **Pan / Strafe** along camera right & up axes
  - `Option+Drag`, `Shift+Scroll`, or Scroll wheel: **Dolly / Zoom**
  - `0 / 1 / 2 / 3`: Reset / Front / Right / Top snaps, plus seamless **Active Cut** camera adoption
- **Gizmos & Stage Clipping Gate (`TScene3DDirector`):**
  - `r32Uint` GPU Pick ID selection, 3-axis RGB Translate arrows, emerald Rotate-Y ring, and `StageObstacleGrid` actor-vs-stage collision detection with radial collision-free `suggested_pos` nudge
- **Timeline & Synced Audio (`TTimeline` + `TAudioTimelineSync`):**
  - Sticky Time Ruler & pinned rows (`Camera Cuts`, `Dialogue`), ruler-only playhead scrubbing, collapsible layer subtracks (`Waypoints`, `Look-At`, `Hints`), and `AVAudioPlayer` synced playback (`audio_sync_load` / `play` / `pause` / `seek` / `set_volume`).
