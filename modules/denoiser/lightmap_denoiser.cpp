// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "lightmap_denoiser.h"

#include "oidn_wrapper.h"

LightmapDenoiser* OIDNLightmapDenoiser::create_oidn_denoiser() {
    return memnew(OIDNLightmapDenoiser);
}

void OIDNLightmapDenoiser::make_default_denoiser() {
    create_function = create_oidn_denoiser;
}

Ref<Image> OIDNLightmapDenoiser::denoise_image(const Ref<Image>& p_image) {
    Ref<Image> img = p_image->duplicate();

    img->convert(Image::FORMAT_RGBF);

    PoolByteArray data = img->get_data();
    {
        PoolByteArray::Write w = data.write();
        if (!oidn_denoise(
                device,
                (float*)w.ptr(),
                img->get_width(),
                img->get_height()
            )) {
            return p_image;
        }
    }

    img->create(
        img->get_width(),
        img->get_height(),
        false,
        img->get_format(),
        data
    );
    return img;
}

OIDNLightmapDenoiser::OIDNLightmapDenoiser() {
    device = oidn_denoiser_init();
}

OIDNLightmapDenoiser::~OIDNLightmapDenoiser() {
    oidn_denoiser_finish(device);
}
