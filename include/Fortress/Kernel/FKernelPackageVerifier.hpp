#ifndef FORTRESS_KERNEL_FKERNELPACKAGEVERIFIER_HPP
#define FORTRESS_KERNEL_FKERNELPACKAGEVERIFIER_HPP

#include "Fortress/Core/FTypes.hpp"

namespace Fortress::Kernel {

enum class EKernelPackageVerifyStatus : Fortress::Core::uint8 {
    None = 0u,
    Pass,
    PassUnsigned,
    FailMalformed,
    FailBadMagic,
    FailSignatureUnsupported,
};

struct FKernelPackageVerifierStats {
    Fortress::Core::uint64 VerifyRequestCount = 0;
    Fortress::Core::uint64 VerifySuccessCount = 0;
    Fortress::Core::uint64 VerifyFailureCount = 0;
    EKernelPackageVerifyStatus LastStatus = EKernelPackageVerifyStatus::None;
        bool RequireDetachedSignature = true;
};

class FKernelPackageVerifier {
  public:
    static bool Initialize();
    static bool VerifyBuffer(const void *buffer,
                             Fortress::Core::uint32 bufferBytes,
                             bool hasDetachedSignature,
                             EKernelPackageVerifyStatus &outStatus);
    static void SetRequireDetachedSignature(bool required);
    static bool IsRequireDetachedSignature();
    static void GetStats(FKernelPackageVerifierStats &outStats);
    static const char *GetStatusName(EKernelPackageVerifyStatus status);
};

} // namespace Fortress::Kernel

#endif
