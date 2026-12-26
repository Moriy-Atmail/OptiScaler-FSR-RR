#pragma once
#include "SysUtils.h"

#include <DirectXMath.h>
#include <cstdint>
#include <memory>
#include <string_view>

struct ID3D12Device;
struct ID3D12GraphicsCommandList;
struct ID3D12Resource;

struct ffxDispatchDescDenoiserIndirectSpecular;
struct ffxDispatchDescDenoiserIndirectDiffuse;
struct ffxDispatchDescDenoiser;

class FSRDPreprocessor_Dx12
{
  public:

    enum class ConvFlags : uint32_t
    {
        None = 0,

        NonGammaAlbedo =        1 << 0,
        IsDepthLinear =         1 << 1,
        IsRoughnessPacked =     1 << 2,
        Mode2Signal =           1 << 3,

        Debug =                 1 << 16,
        DebugModeMask =         0xFF << 16,

        DebugOutRadiance =      Debug,

        DebugInSpecHitDist =    1 << 17 | Debug,
        DebugInMotion =         2 << 17 | Debug,
        DebugInNormals =        3 << 17 | Debug,
        DebugInRoughness =      4 << 17 | Debug,
        DebugInDiffAlbedo =     5 << 17 | Debug,
        DebugInSpecAlbedo =     6 << 17 | Debug,

        DebugOutFusedAlbedo =   7 << 17 | Debug,
        DebugOutLinearDepth =   8 << 17 | Debug,
        DebugOutMotion =        9 << 17 | Debug,
        DebugOutNormals =       10 << 17 | Debug,
        DebugOutSpecAlbedo =    11 << 17 | Debug,
        DebugOutDiffAlbedo =    12 << 17 | Debug,

        DebugOutDepthDelta =    13 << 17 | Debug,
        NormDepth =             14 << 17 | Debug,

        DebugAlbedoError =      15 << 17 | Debug,

        DebugFloorVariance =    16 << 17 | Debug,
        DebugFloorColor =       17 << 17 | Debug,
    };

    enum class CompFlags : uint32_t
    {
        None =                  0,
        RawSourceBlit =         1 << 0,
        ScaleSrc =              1 << 1,
        Mode2Signal =           1 << 2,

        Debug =                 1 << 16,
        DebugModeMask =         0xFF << 16,

        DebugCorrelation =      1 << 17 | Debug,
        DebugSkipSignal =       2 << 17 | Debug,
        DebugDenoiserOutput =   3 << 17 | Debug,
        DebugSignal1 =          4 << 17 | Debug,
        DebugSignal2 =          5 << 17 | Debug,
    };

    union InputResources
    {
        struct
        {
            ID3D12Resource* InColor;
            ID3D12Resource* InDepth;
            ID3D12Resource* InMotionVectors;
            ID3D12Resource* InNormals;
            ID3D12Resource* InRoughness;
            ID3D12Resource* InSpecHitDist;
            ID3D12Resource* InDiffAlbedo;
            ID3D12Resource* InSpecAlbedo;
            ID3D12Resource* InBiasMask;
        };

        ID3D12Resource* AsArray[9];
    };

    struct ConversionDesc
    {
        InputResources Resources;

        DirectX::XMFLOAT4X4 InvViewMatrix;
        DirectX::XMFLOAT4X4 InvProjMatrix;
        DirectX::XMFLOAT4X4 PrevViewMatrix;

        DirectX::XMFLOAT4 RenderSize;

        float NearPlane;
        float FarPlane;

        float FloorIsolation;

        uint32_t Flags;
    };

    struct CompositionDesc
    {
        DirectX::XMFLOAT4 DstTexSize;
        float CorrelationBias;
        uint32_t Flags;

        ID3D12Resource* InRawColor;
        ID3D12Resource* InColorBeforeParticles;
    };

  public:

    FSRDPreprocessor_Dx12(std::string_view name, ID3D12Device* pDev, bool isMode2);

    ~FSRDPreprocessor_Dx12();

    bool IsInit() const;

    std::string_view GetName() const;

    bool SetMaxRenderSize(uint32_t width, uint32_t height);

    bool DispatchConversion(ID3D12GraphicsCommandList* cmdList, const ConversionDesc& desc);

    void GetSignal121(ffxDispatchDescDenoiserIndirectSpecular& specDesc,
                      ffxDispatchDescDenoiserIndirectDiffuse& diffDesc,
                      ffxDispatchDescDenoiser& dispatchDesc,
                      bool isMode2) const;

    bool DispatchComposition(ID3D12GraphicsCommandList* cmdList, const CompositionDesc& desc);

    ID3D12Resource* GetCompositionOutput() const;

    bool Blit(ID3D12GraphicsCommandList* cmdList, ID3D12Resource* srcTex, ID3D12Resource* dstTex,
              DirectX::XMFLOAT2 dim = {}) const;

  private:
    struct Impl;

    std::unique_ptr<Impl> m_impl;
    std::string_view m_InstanceName;
    bool m_IsInitialized;
};
