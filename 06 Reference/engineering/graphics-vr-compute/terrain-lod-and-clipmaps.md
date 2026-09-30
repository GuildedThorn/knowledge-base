---
summary: "Terrain rendering uses level-of-detail, tiling, clipmaps, streaming, and crack prevention to keep large worlds interactive."
status: active
tags: [reference, engineering, graphics, terrain]
private: false
---

# Terrain LOD and Clipmaps

## Purpose

Terrain rendering uses level-of-detail, tiling, clipmaps, streaming, and crack prevention to keep large worlds interactive.

## Core Model

- Geometry clipmaps keep concentric rings of terrain detail around the viewer.
- Chunked LOD, quadtrees, skirts, morphing, and tessellation manage detail transitions.
- Texture/height streaming and cache policy are as important as mesh generation.

## Engineering Notes

- Pick LOD strategy based on camera speed, altitude range, editability, and data source.
- Measure popping, cracks, CPU generation time, GPU vertex cost, and texture bandwidth.
- Keep coordinate precision in mind for planetary or very large worlds.

## Sources

- Losasso and Hoppe - Geometry Clipmaps - https://hhoppe.com/geomclipmap.pdf
- GPU Gems 2 - Terrain Rendering Using GPU-Based Geometry Clipmaps - https://developer.nvidia.com/gpugems/gpugems2/part-i-geometric-complexity/chapter-2-terrain-rendering-using-gpu-based-geometry
- Godot 3D docs - https://docs.godotengine.org/en/stable/tutorials/3d/index.html

## Related

- [[06 Reference/engineering/graphics-vr-compute/graphics-vr-compute-index|Graphics, VR, and GPU Compute - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
