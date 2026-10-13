#include "Fortress/Kernel/FKernelPackageVerifier.hpp"

namespace Fortress::Kernel {

namespace {

static bool GInitialized = false;
static bool GRequireDetachedSignature = true;
static FKernelPackageVerifierStats GStats = {};

} // namespace

bool FKernelPackageVerifier::Initialize() {
    GInitialized = true;
    GStats = FKernelPackageVerifierStats{};
    GRequireDetachedSignature = true;
    GStats.RequireDetachedSignature = GRequireDetachedSignature;
    return true;
}

bool FKernelPackageVerifier::VerifyBuffer(const void *buffer,
                                          Fortress::Core::uint32 bufferBytes,
                                          bool hasDetachedSignature,
                                          EKernelPackageVerifyStatus &outStatus) {
    outStatus = EKernelPackageVerifyStatus::FailMalformed;
    if (!GInitialized) {
        return false;
    }

    GStats.VerifyRequestCount++;

    if (buffer == nullptr || bufferBytes == 0u) {
        outStatus = EKernelPackageVerifyStatus::FailMalformed;
        GStats.VerifyFailureCount++;
        GStats.LastStatus = outStatus;
        GStats.RequireDetachedSignature = GRequireDetachedSignature;
        return false;
    }

    const char *bufferBytesView = static_cast<const char *>(buffer);
    if (bufferBytes < 4u || bufferBytesView[0] != 'P' || bufferBytesView[1] != 'K' || bufferBytesView[2] != 'G' ||
        bufferBytesView[3] != '1') {
        outStatus = EKernelPackageVerifyStatus::FailBadMagic;
        GStats.VerifyFailureCount++;
        GStats.LastStatus = outStatus;
        GStats.RequireDetachedSignature = GRequireDetachedSignature;
        return false;
    }

    if (!hasDetachedSignature && GRequireDetachedSignature) {
        outStatus = EKernelPackageVerifyStatus::FailSignatureUnsupported;
        GStats.VerifyFailureCount++;
        GStats.LastStatus = outStatus;
        GStats.RequireDetachedSignature = GRequireDetachedSignature;
        return false;
    }

    if (!hasDetachedSignature) {
        outStatus = EKernelPackageVerifyStatus::PassUnsigned;
    } else {
        outStatus = EKernelPackageVerifyStatus::Pass;
    }

    GStats.VerifySuccessCount++;
    GStats.LastStatus = outStatus;
    GStats.RequireDetachedSignature = GRequireDetachedSignature;
    return true;
}

void FKernelPackageVerifier::SetRequireDetachedSignature(bool required) {
    GRequireDetachedSignature = required;
    GStats.RequireDetachedSignature = required;
}

bool FKernelPackageVerifier::IsRequireDetachedSignature() {
    return GRequireDetachedSignature;
}

void FKernelPackageVerifier::GetStats(FKernelPackageVerifierStats &outStats) {
    outStats = GStats;
}

const char *FKernelPackageVerifier::GetStatusName(EKernelPackageVerifyStatus status) {
    switch (status) {
    case EKernelPackageVerifyStatus::None:
        return "NONE";
    case EKernelPackageVerifyStatus::Pass:
        return "PASS";
    case EKernelPackageVerifyStatus::PassUnsigned:
        return "PASS_UNSIGNED";
    case EKernelPackageVerifyStatus::FailMalformed:
        return "FAIL_MALFORMED";
    case EKernelPackageVerifyStatus::FailBadMagic:
        return "FAIL_BAD_MAGIC";
    case EKernelPackageVerifyStatus::FailSignatureUnsupported:
        return "FAIL_SIG_UNSUPPORTED";
    default:
        return "UNKNOWN";
    }
}

} // namespace Fortress::Kernel
