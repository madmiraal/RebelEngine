// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#include "lightmap_denoiser.h"

#include "oidn_wrapper.h"

OIDNLightmapDenoiser::OIDNLightmapDenoiser() {
    oidn_device = OIDN::create_device();
}

OIDNLightmapDenoiser::~OIDNLightmapDenoiser() {
    OIDN::destroy_device(oidn_device);
}

Ref<Image> OIDNLightmapDenoiser::denoise_image(const Ref<Image>& image) {
    Ref<Image> denoised_image = image->duplicate();
    denoised_image->convert(Image::FORMAT_RGBF);

    PoolByteArray denoised_image_data = denoised_image->get_data();
    if (!OIDN::denoise(
            oidn_device,
            denoised_image_data.write().ptr(),
            denoised_image->get_width(),
            denoised_image->get_height()
        )) {
        return image;
    }
    denoised_image->create(
        denoised_image->get_width(),
        denoised_image->get_height(),
        false,
        denoised_image->get_format(),
        denoised_image_data
    );
    return denoised_image;
}

LightmapDenoiser* OIDNLightmapDenoiser::create_oidn_denoiser() {
    return memnew(OIDNLightmapDenoiser);
}

void OIDNLightmapDenoiser::make_default_denoiser() {
    create_function = create_oidn_denoiser;
}
