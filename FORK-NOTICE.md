# Fork Notice and Attribution

This repository is a **modified fork** of [OptiScaler](https://github.com/optiscaler/OptiScaler),
distributed under the **GNU General Public License v3.0**, the same licence as upstream.
The full licence text is in [LICENSE](LICENSE).

Modifications in this fork were made by **Olivier Pelgrin**, beginning **September 2026**.

The purpose of this fork is to make **AMD FSR Ray Regeneration (FSR-RR)** usable in games that
expose **NVIDIA DLSS Ray Reconstruction**, initially targeting **Cyberpunk 2077** on **DirectX 12**.
It is not a general-purpose replacement for upstream OptiScaler.

---

## Lineage

This work stands on three upstream projects. None of it originates here.

| Layer | Source | Author(s) | What it provides |
|---|---|---|---|
| Base | [optiscaler/OptiScaler](https://github.com/optiscaler/OptiScaler) | cdozdil, TheRazerMD, FakeMichau and contributors | The entire OptiScaler framework — upscaler translation, NGX/FFX interception, frame generation, overlay |
| FSR-RR implementation | [ZachHembree/OptiScaler](https://github.com/ZachHembree/OptiScaler), branch `ffx-denoise-experimental` | Zach Hembree | The DLSS-RR → FSR-RR translation layer: `FSRDFeature_Dx12`, the `fsrd_preprocess` shader suite, and the FFX denoiser integration |
| Additional fixes | [LordRhysJones/OptiRR](https://github.com/LordRhysJones/OptiRR) | LordRhysJones | Two correctness fixes to the FSR-RR path (see below) |

This fork is based on `ZachHembree/OptiScaler` at `18ac686a`
(`ffx-denoise-experimental`, 2026-05-23), which is itself derived from upstream OptiScaler `v0.9.2`.

Every commit inherited from these projects retains its original author in git history.

---

## Changes made in this fork

Commits authored here, on top of `ZachHembree/OptiScaler@18ac686a`:

### Cherry-picked from `LordRhysJones/OptiRR` (original authorship preserved)

- **`2ee5cd1e`** — Fix undefined behaviour in `FSRDOutputComp.hlsl`. Out-of-bounds threads returned
  before `GroupMemoryBarrierWithGroupSync()` while in-bounds threads in the same group reached it,
  corrupting the shared-memory blend for any output resolution not divisible by 8.
- **`5d4cf37e`** — Guard against unstable far-plane derivation. With reverse-Z infinite projection
  matrices, `farPlane = abs(-B/A)` divides by a near-zero value, producing a jittering cutoff that
  made distant geometry flicker between valid and skipped paths.

### Authored in this fork

- **`c738ee32`** — Rebuild the precompiled FSRD shader blobs so the HLSL fix above actually takes
  effect. The upstream commit patched `.hlsl` source but left the committed `.cso`/`.h` stale.
  Blobs are produced by the project's own `FxCompile` step (shader model 6.6,
  `/enable-16bit-types`), not by `shader_tools/build_precompiled_shader.bat`, which targets
  `cs_6_0` without 16-bit types and miscompiles these shaders.
- **`7150d4cb`** — Port FSR4 model selection for `amdxcffx64` 2.3.0 from upstream OptiScaler.
  AMD changed the `createModel` ABI in 2.3.0 by adding a third parameter. The older branch only
  knew the 2.1/2.2 byte patterns, and its generic-prologue fallback pattern matched an unrelated
  function inside the 66 MB driver DLL, then called it with the wrong signature — a hard crash on
  the first frame of any FSR4 upscale, which Ray Regeneration always triggers.
  **Upstream 2.3.0 support authored by FakeMichau**; taken from `optiscaler/OptiScaler` master.

---

## Build notes

- The project pins platform toolset `v143` (Visual Studio 2022). On Visual Studio 2026, build with
  `-p:PlatformToolset=v145`. No source changes are required.
- HLSL under `shaders/fsrd_preprocess/precompile/` is compiled by the build via `FxCompile`.
  Because MSBuild's check is timestamp-based, `touch` a `.hlsl` if an edit appears to be ignored.

## Third-party components

Upstream's own credits and third-party notices are retained in [README.md](README.md) and are not
superseded by this document.
