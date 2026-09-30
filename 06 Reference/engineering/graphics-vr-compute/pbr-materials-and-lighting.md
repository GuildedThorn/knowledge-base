---
summary: "Physically based rendering models materials and light with energy-aware parameters such as base color, roughness, metallic, normals, and environment lighting."
status: active
tags: [reference, engineering, graphics, pbr]
private: false
---

# PBR Materials and Lighting

## Purpose

Physically based rendering models materials and light with energy-aware parameters such as base color, roughness, metallic, normals, and environment lighting.

## Core Model

- PBR separates material properties from lighting so assets respond consistently across environments.
- Common metallic/roughness workflows encode base color, metalness, roughness, normal, ambient occlusion, and emissive maps.
- Image-based lighting and tone mapping are major contributors to believable results.

## Engineering Notes

- Keep units, exposure, color space, and texture import settings consistent across the asset pipeline.
- Avoid painting lighting into albedo textures unless the style requires it.
- Validate materials under multiple lighting environments, not only the author's scene.

## Sources

- Filament PBR documentation - https://google.github.io/filament/Filament.html
- glTF 2.0 PBR material model - https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#materials
- Godot PBR materials - https://docs.godotengine.org/en/stable/tutorials/3d/standard_material_3d.html

## Related

- [[06 Reference/engineering/graphics-vr-compute/graphics-vr-compute-index|Graphics, VR, and GPU Compute - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
