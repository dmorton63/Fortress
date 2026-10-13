#include "Fortress/Kernel/FKernelSyscallDispatcher.hpp"

namespace Fortress::Kernel {

namespace {

static constexpr Fortress::Core::uint32 GMaxSyscallHandlers = 64u;

struct FKernelSyscallSlot {
    bool InUse = false;
    FKernelSyscallHandler Handler = nullptr;
    void *Context = nullptr;
};

static bool GInitialized = false;
static FKernelSyscallSlot GSlots[GMaxSyscallHandlers] = {};
static FKernelSyscallDispatcherStats GStats = {};

} // namespace

bool FKernelSyscallDispatcher::Initialize(Fortress::Core::uint32 abiVersion) {
    if (abiVersion == 0u) {
        return false;
    }

    GInitialized = true;
    GStats = FKernelSyscallDispatcherStats{};
    GStats.AbiVersion = abiVersion;
    for (Fortress::Core::uint32 i = 0u; i < GMaxSyscallHandlers; i++) {
        GSlots[i] = FKernelSyscallSlot{};
    }

    return true;
}

bool FKernelSyscallDispatcher::RegisterHandler(Fortress::Core::uint32 syscallId,
                                               FKernelSyscallHandler handler,
                                               void *context) {
    if (!GInitialized || handler == nullptr || syscallId >= GMaxSyscallHandlers) {
        GStats.FailedRegisterCount++;
        return false;
    }

    FKernelSyscallSlot &slot = GSlots[syscallId];
    if (!slot.InUse) {
        GStats.RegisteredHandlerCount++;
    }

    slot = FKernelSyscallSlot{
        .InUse = true,
        .Handler = handler,
        .Context = context,
    };
    return true;
}

void FKernelSyscallDispatcher::GetRegisteredHandlers(Fortress::Core::uint32 *outSyscallIds,
                                                     Fortress::Core::uint32 capacity,
                                                     Fortress::Core::uint32 &outCount) {
    outCount = 0u;
    if (!GInitialized || outSyscallIds == nullptr || capacity == 0u) {
        return;
    }

    for (Fortress::Core::uint32 i = 0u; i < GMaxSyscallHandlers && outCount < capacity; i++) {
        if (!GSlots[i].InUse || GSlots[i].Handler == nullptr) {
            continue;
        }

        outSyscallIds[outCount++] = i;
    }
}

bool FKernelSyscallDispatcher::Dispatch(Fortress::Core::uint32 syscallId,
                                        Fortress::Core::uint64 arg0,
                                        Fortress::Core::uint64 arg1,
                                        Fortress::Core::uint64 arg2,
                                        Fortress::Core::uint64 arg3,
                                        Fortress::Core::uint64 &outResult) {
    outResult = 0u;
    GStats.LastSyscallId = syscallId;
    GStats.LastResult = 0u;
    GStats.LastDispatchOk = false;
    if (!GInitialized || syscallId >= GMaxSyscallHandlers) {
        GStats.InvalidDispatchCount++;
        return false;
    }

    const FKernelSyscallSlot &slot = GSlots[syscallId];
    if (!slot.InUse || slot.Handler == nullptr) {
        GStats.InvalidDispatchCount++;
        return false;
    }

    GStats.DispatchCount++;
    outResult = slot.Handler(arg0, arg1, arg2, arg3, slot.Context);
    GStats.LastResult = outResult;
    GStats.LastDispatchOk = true;
    return true;
}

void FKernelSyscallDispatcher::GetStats(FKernelSyscallDispatcherStats &outStats) {
    outStats = GStats;
}

} // namespace Fortress::Kernel
