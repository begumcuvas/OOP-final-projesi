#pragma once
// ============================================================
// PEBDetector.h — Process Environment Block Dedektörü
// Teknikler: BeingDebugged bayrağı, NtQueryInformationProcess
// ============================================================
#ifndef PEB_DETECTOR_H
#define PEB_DETECTOR_H

#include "IDetector.h"
#include <windows.h>
#include <winternl.h>

// NtQueryInformationProcess için typedef
typedef NTSTATUS(NTAPI* NtQueryInfoProcess)(
    HANDLE, UINT, PVOID, ULONG, PULONG
);

class PEBDetector : public IDetector {
public:
    PEBDetector();
    ~PEBDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkPEBBeingDebugged();
    DetectionResult checkNtQueryInformationProcess();
    DetectionResult checkPEBNtGlobalFlag();
};

#endif // PEB_DETECTOR_H
