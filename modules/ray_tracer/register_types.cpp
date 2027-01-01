// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "register_types.h"

#include "lightmap_ray_tracer.h"

void register_ray_tracer_types() {
    EmbreeLightmapRayTracer::make_default_ray_tracer();
}

void unregister_ray_tracer_types() {}
