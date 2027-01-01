// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "register_types.h"

#include "core/project_settings.h"
#include "light_mapper.h"
#include "scene/3d/lightmap.h"

#ifndef _3D_DISABLED
static LightMapper* create_cpu_light_mapper() {
    return memnew(CPULightMapper);
}
#endif

void register_light_mapper_types() {
    GLOBAL_DEF("rendering/cpu_light_mapper/quality/low_quality_ray_count", 64);
    GLOBAL_DEF(
        "rendering/cpu_light_mapper/quality/medium_quality_ray_count",
        256
    );
    GLOBAL_DEF(
        "rendering/cpu_light_mapper/quality/high_quality_ray_count",
        512
    );
    GLOBAL_DEF(
        "rendering/cpu_light_mapper/quality/ultra_quality_ray_count",
        1024
    );
#ifndef _3D_DISABLED
    LightMapper::create_cpu = create_cpu_light_mapper;
#endif
}

void unregister_light_mapper_types() {}
