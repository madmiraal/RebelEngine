// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#ifndef LIGHTMAP_DENOISER_H
#define LIGHTMAP_DENOISER_H

#include "scene/3d/lightmap.h"

class OIDNLightmapDenoiser : public LightmapDenoiser {
    GDCLASS(OIDNLightmapDenoiser, LightmapDenoiser);

public:
    OIDNLightmapDenoiser();
    ~OIDNLightmapDenoiser() override;

    Ref<Image> denoise_image(const Ref<Image>& image) override;

    static LightmapDenoiser* create_oidn_denoiser();
    static void make_default_denoiser();

protected:
    void* oidn_device = nullptr;
};

#endif // LIGHTMAP_DENOISER_H
