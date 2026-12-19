# Chadot Engine : Godot for Chads

<img width="2560" height="1386" alt="Chadot Screenshot" src="https://github.com/user-attachments/assets/aa405b1f-2e6a-4089-86a1-c4dc177c0523"/>

## What's Chadot?

Chadot is a fork of the Godot Engine focused on adding critical missing features and giving developers more control over how the engine behaves.
It provides a fully customizable rendering pipeline with support for systems such as PHLMS, ReLight, JenovaFX etc. allowing developers to build and tailor their rendering workflow to their needs.

> **Note:** The project is primarily focused on **Microsoft Windows**.   
> While most features are expected to work on Linux, Linux support is not a primary development target.

# 𝕱𝖊𝖆𝖙𝖚𝖗𝖊𝖘

### Core Features
- C++ Scripting Powered by [Jenova Framework](https://github.com/Jenova-Framework)
- Native Lottie Vector Animation Rendering Support
- Voxel-Friendly Triangle-Based Lightmap Unwrapper/Packer

### Rendering Features
- Per-Light Hybrid Light Mapping and Shadow-Masking (PHLMS)
- High-Performance Per-Strand Hair & Fur Rendering (Jenova Fibers)
- Neural Renderer Integration Powered by NVIDIA™ DLSS 5 (DirectX 12)
- NVIDIA™ DLSS Upscaler (Super Resolution) Integration (DirectX 12)
- Full G-Buffer Access in Post-Processing Shaders
- Extended G-Buffer Render Channels (Albedo & Tangents)
- Custom Lightmap Support with ReLight Integration
- Per-Viewport Global Material Override (Environment)
- Six-Way Lighting Volumetric/Foliage Materials Integration
- Custom Panorama Reflections for Reflection Probes
- Ground-truth Geometry Masking (Real-Time Cryptomatte)
- Support for Indirect Mesh Rendering using Compute Shaders
- **LightFabricate3D** Allowing Custom Lightmaps Per-Node/Nodes
- **LightProbeCluster3D** Allowing Custom Light Probes Per-Area
- **LightProbeTransfer** Allowing to Import Probes from External Bakers

### Other Features
- **NodleContainer** CSS3 Inspired Responsive UI Layout Engine [[*](https://www.youtube.com/watch?v=7hsMuX_nm9U)]
- **MeshInstanceEx3D** (aka RayCompute3D) Integration
- **GameRecorder3D** Integration for Cinematic/Replay
- **Handicam3D** Integration for Handheld Camera Simulation
- **FreeCamera3D** Integration for Free-flying Camera
- **Section** for Visual Grouping Scene Tree Nodes

### Work in Progress
- New API and SDK for Engine Internals
- ReLight Lightmapper Integration

# 𝕷𝖎𝖈𝖊𝖓𝖘𝖊

**Chadot uses a mixed licensing model.**

The original Godot Engine codebase remains licensed under the terms of the MIT License. Any code inherited directly from Godot continues to follow its original license.

Additional features, modifications and components introduced by Chadot may be released under different licenses. Unless explicitly stated otherwise, changes and additions are considered to be licensed under MIT.

Some features may be licensed under the **PJPPL v1.0** or other licenses specified by the author. When a feature is added, license information is included in commit messages, source files or accompanying documentation. If no alternative license is explicitly specified, the code is considered to be licensed under the MIT License by default.

### Projekt Jenova Public Proprietary License (PJPPL v1.0)
Code licensed under PJPPL v1.0 is publicly visible for transparency and integration with the Chadot source tree. However, visibility of the source code does not grant permission to copy, redistribute, modify, reuse or incorporate that code into other projects unless explicitly permitted by its license.

Features distributed under PJPPL v1.0 may only be used through official binaries provided by the author. Any use of the licensed code outside of those official distributions is prohibited unless prior written permission has been granted.

Engine binaries can be verified by their SHA-256 hash and checked against [the official registry](https://chadot-engine.github.io/authorized-builds/). **As long as the engine binaries remain unmodified and match the hashes provided by the registry, they comply with the license and are allowed to be used and redistributed.**

The terms of PJPPL v1.0 and other Chadot specific licenses may be revised in future versions.

## AI Policy
Chadot is developed by a real developer who understands the engine, its architecture and the problems it aims to solve.

While AI tools can be useful for research, prototyping and exploring ideas, all development and design decisions are made by a human. I do not rely on AI generated code for the project's implementation, as I believe complex engine development still requires a level of understanding, judgment, and long term maintenance that current AI tools cannot reliably provide.

All code in Chadot is written and reviewed manually. **Pull requests and Issues containing AI generated code/content will not be accepted.**
