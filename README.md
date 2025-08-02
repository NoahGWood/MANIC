# MANIC - Modern ASIC/Nanofab Integrate CAD
MANIC is a modern, lightweight alternative to Magic VLSI for ASIC and microfabrication layout design.  
Built in C++ with [ImGui](https://github.com/ocornut/imgui) and [EnTT](https://github.com/skypjack/entt), it aims to combine **ease of use**, **modern UI/UX**, and **compatibility with industry-standard formats (LEF/DEF/GDSII)**.

![](./docs/imgs/manic.png)

## Features (MVP In Progress)

- [x] **Interactive 2D Layout Editor**
  - [x] Pan/zoom canvas with snap-to-grid
  - [x] Polygon, rectangle, line, circle, and ellipse tools
  - [x] Erase and undo/redo using a command stack
- [x] **Layer Management**
  - [x] Color and thickness per layer
  - [ ] Active layer selection (planned)
  - [ ] Hide/show layers and reordering (planned)
- [x] **Entity-Component System**
  - [x] Shapes, layers, and settings stored as components
  - [ ] Future support for hierarchical cell prefabs
- [ ] **Scene Management**
  - [ ] Planned: Save/load (JSON), GDSII export
  - [ ] Planned: Basic DRC (min width/spacing)

---

## Why MANIC?

Existing layout tools ([Magic](http://opencircuitdesign.com/magic/), [KLayout](https://www.klayout.de/)) are powerful but dated and unintuitive.  
MANIC aims to provide:

- Modern UI/UX built for fast workflows
- Seamless integration with open-source ASIC flows
- Extensible architecture for new features (3D visualization, prefab libraries)

## Build Instructions

### Dependencies

- C++17 or newer
- [ImGui](https://github.com/ocornut/imgui)
- [EnTT](https://github.com/skypjack/entt)
- [BGFX](https://github.com/bkaradzic/bgfx) (planned for 3D)
- [OpenROAD LEF/DEF Parser](https://github.com/The-OpenROAD-Project/OpenROAD) (future integration)

### Steps

---

```bash
git clone https://github.com/NoahGWood/MANIC.git
cd MANIC
./build.sh
```

## Roadmap

See [ROADMAP.md](./docs/ROADMAP.md) for detailed milestones.
 For immediate tasks, see [TODO.md](./docs/TODO.md).

---

## License
GPLv3 License (see `LICENSE` for details)

---

## Status
**Early Development** Core engine scaffolding and initial 2D layout features in progress. 3D extrusion and DRC coming soon.

---

## Inspiration
Built as a modern successor to **Magic VLSI**, with integrated 3D support and a modular architecture suitable for both CMOS and photonic chip design.
