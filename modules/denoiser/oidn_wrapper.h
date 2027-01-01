// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#ifndef OIDN_WRAPPER_H
#define OIDN_WRAPPER_H

namespace OIDN {
void* create_device();
void destroy_device(void* oidn_device);
bool denoise(void* oidn_device, void* rgb_float_data, int width, int height);
} // namespace OIDN

#endif // OIDN_WRAPPER_H
