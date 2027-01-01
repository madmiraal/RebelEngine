// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "oidn_wrapper.h"

#include "core/error_macros.h"
#include "core/ustring.h"
#include "third-party/oidn/include/OpenImageDenoise/oidn.h"

namespace OIDN {
void* create_device() {
    auto* new_oidn_device = oidnNewDevice(OIDN_DEVICE_TYPE_CPU);
    oidnCommitDevice(new_oidn_device);
    return new_oidn_device;
}

void destroy_device(void* oidn_device) {
    oidnReleaseDevice(static_cast<OIDNDevice>(oidn_device));
}

bool denoise(
    void* oidn_device,
    void* rgb_float_data,
    const int width,
    const int height
) {
    OIDNFilter oidn_filter =
        oidnNewFilter(static_cast<OIDNDevice>(oidn_device), "RTLightmap");
    // Set filter parameters.
    oidnSetSharedFilterImage(
        oidn_filter,
        "color",
        rgb_float_data,
        OIDN_FORMAT_FLOAT3,
        width,
        height,
        0,
        0,
        0
    );
    oidnSetSharedFilterImage(
        oidn_filter,
        "output",
        rgb_float_data,
        OIDN_FORMAT_FLOAT3,
        width,
        height,
        0,
        0,
        0
    );
    oidnSetFilter1b(oidn_filter, "hdr", true);
    oidnCommitFilter(oidn_filter);
    oidnExecuteFilter(oidn_filter);

    const char* message;
    ERR_FAIL_COND_V_MSG(
        oidnGetDeviceError(static_cast<OIDNDevice>(oidn_device), &message)
            != OIDN_ERROR_NONE,
        false,
        "LightmapDenoiser: " + String(message)
    );

    oidnReleaseFilter(oidn_filter);
    return true;
}
} // namespace OIDN
