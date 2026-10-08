#ifndef FORTRESS_KERNEL_FKERNELRUNTIMELOOP_HPP
#define FORTRESS_KERNEL_FKERNELRUNTIMELOOP_HPP

#include "Fortress/Kernel/FKernelBootstrap.hpp"

namespace Fortress::Kernel {

void RunRuntimeLoop(FKernelRuntimeContext &runtime);
void RequestDesktopModeSet(bool enabled);
bool IsDesktopModeEnabled();
bool IsDesktopModeReady();

} // namespace Fortress::Kernel

#endif
