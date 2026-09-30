---
summary: "Rendering, GPU architecture, shaders, VR latency, OpenXR, spatial audio, terrain LOD, and profiling notes."
status: active
tags: [reference, engineering, graphics, vr, gpu, index]
private: false
---

# Graphics, VR, and GPU Compute - Index

## Purpose

Rendering, GPU architecture, shaders, VR latency, OpenXR, spatial audio, terrain LOD, and profiling notes.

## Notes

- [[06 Reference/engineering/graphics-vr-compute/compute-shaders-and-gpgpu|Compute Shaders and GPGPU]] - Compute shaders run general-purpose parallel work on the GPU, useful for simulation, culling, image processing, particles, and data transforms.
- [[06 Reference/engineering/graphics-vr-compute/ecs-scene-graphs-and-game-architecture|ECS, Scene Graphs, and Game Architecture]] - Game engines organize objects through scene graphs, entity-component systems, or hybrids; each changes data layout and update flow.
- [[06 Reference/engineering/graphics-vr-compute/gpu-cpu-profiling-workflow|GPU and CPU Profiling Workflow]] - Graphics performance work starts by identifying whether the frame is CPU-bound, GPU-bound, sync-bound, memory-bound, or presentation-bound.
- [[06 Reference/engineering/graphics-vr-compute/gpu-architecture-simt-memory-and-tensor-cores|GPU Architecture: SIMT, Memory, and Tensor Cores]] - GPU performance depends on SIMT execution, occupancy, memory hierarchy, bandwidth, synchronization, and specialized matrix/tensor hardware.
- [[06 Reference/engineering/graphics-vr-compute/openxr-architecture|OpenXR Architecture]] - OpenXR standardizes XR application interaction with runtimes through instances, sessions, spaces, swapchains, actions, and extensions.
- [[06 Reference/engineering/graphics-vr-compute/pbr-materials-and-lighting|PBR Materials and Lighting]] - Physically based rendering models materials and light with energy-aware parameters such as base color, roughness, metallic, normals, and environment lighting.
- [[06 Reference/engineering/graphics-vr-compute/rendering-pipeline-gpu-model|Rendering Pipeline and GPU Model]] - Modern GPUs transform scene data into pixels through programmable shader stages, fixed-function rasterization, memory hierarchies, and synchronization.
- [[06 Reference/engineering/graphics-vr-compute/shaders-and-gpu-programming|Shaders and GPU Programming]] - Shaders are small parallel programs that run across vertices, fragments, compute invocations, or other GPU stages.
- [[06 Reference/engineering/graphics-vr-compute/spatial-audio-and-hrtf|Spatial Audio and HRTF]] - Spatial audio uses position, orientation, attenuation, reverberation, and HRTFs to make sound behave plausibly in 3D space.
- [[06 Reference/engineering/graphics-vr-compute/terrain-lod-and-clipmaps|Terrain LOD and Clipmaps]] - Terrain rendering uses level-of-detail, tiling, clipmaps, streaming, and crack prevention to keep large worlds interactive.
- [[06 Reference/engineering/graphics-vr-compute/vr-frame-pacing-and-latency|VR Frame Pacing and Latency]] - VR comfort depends on predictable frame timing, low motion-to-photon latency, reprojection behavior, and avoiding sensor/visual mismatch.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
