# Procedural Placement

An **editor-only Unreal Engine plugin** for procedurally scattering meshes inside a volume, with deterministic randomness and Hierarchical Instanced Static Mesh based rendering.

Built as a learning project to practice **editor-only subsystems**, **Slate editor windows**, and **C++ and editor UI integration**, written entirely in C++ in Unreal Engine.

![Demo](Docs/Demo.gif)

## What it does

- Open the **Procedural Placement** window from the Tools menu.
- The window shows a details view of the placement settings and two buttons: **Randomize Seed** and **Place meshes**.
- Pick an `AVolume` in the level to define the scatter area.
- Configure the settings below.
- Click **Place meshes**: the tool line-traces against the terrain inside the volume and places instances on the ground.
- Instances are batched into a single `HierarchicalInstancedStaticMeshComponent` per mesh (one draw call per mesh, not per instance).
- Same seed and same settings produce the same layout every time.

## Settings

**Placement**

- **Placement Volume**: the volume to scatter inside. Rotation is respected.
- **Mesh To Spawn**: the mesh asset instanced by the tool.
- **Max Slope Angle Degree**: maximum surface slope on which instances can spawn. Steeper hits are skipped.
- **Mesh Count**: number of placement attempts. Some may be rejected by slope or a failed trace.

**Randomization**

- **Randomize Scale** with **Scale Range**: random uniform scale per instance.
- **Randomize Yaw**: random rotation around the vertical axis per instance.
- **Randomization Seed**: same seed and settings reproduce the same layout. The **Randomize Seed** button assigns a new random seed without touching the rest.