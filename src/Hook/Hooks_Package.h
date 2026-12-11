#pragma once

#include "dllmain.h"

namespace Hooks_Package
{
    // LoadPackage + CheckAppOwnership — patches the package store so that
    // user-supplied depots appear owned and accessible.
    void Install();
    void Uninstall();

    // Mark package 0 as changed and trigger CClientAppManager_ProcessPendingLicenseUpdates.
    void NotifyLicenseChanged();

    // Queue one app-specific index rebuild. The next CheckAppOwnership call
    // consumes it on Steam's client thread.
    void RequestLicenseRebuild(AppId_t appId);

    // Retry a deferred license-index rebuild. TryProcessPendingLicenseRefresh
    // used to run only from CheckAppOwnership, so once Steam stopped polling
    // ownership the pending flag never cleared and the injected package stayed
    // invisible. Any other hook that Steam still calls on its client thread
    // can call Tick() to drain it.
    void Tick();

}
