// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "lightmapper.h"

LightmapDenoiser* (*LightmapDenoiser::create_function)() = nullptr;

Ref<LightmapDenoiser> LightmapDenoiser::create() {
    if (create_function) {
        return Ref<LightmapDenoiser>(create_function());
    }
    return Ref<LightmapDenoiser>();
}

LightmapRayTracer* (*LightmapRayTracer::create_function)() = nullptr;

Ref<LightmapRayTracer> LightmapRayTracer::create() {
    if (create_function) {
        return Ref<LightmapRayTracer>(create_function());
    }
    return Ref<LightmapRayTracer>();
}

Lightmapper::CreateFunc Lightmapper::create_custom = nullptr;
Lightmapper::CreateFunc Lightmapper::create_gpu    = nullptr;
Lightmapper::CreateFunc Lightmapper::create_cpu    = nullptr;

Ref<Lightmapper> Lightmapper::create() {
    Lightmapper* lm = nullptr;
    if (create_custom) {
        lm = create_custom();
    }

    if (!lm && create_gpu) {
        lm = create_gpu();
    }

    if (!lm && create_cpu) {
        lm = create_cpu();
    }
    if (!lm) {
        return Ref<Lightmapper>();
    } else {
        return Ref<Lightmapper>(lm);
    }
}

Lightmapper::Lightmapper() {}
