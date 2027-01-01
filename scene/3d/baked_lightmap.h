// SPDX-FileCopyrightText: 2023 Rebel Engine contributors
// SPDX-FileCopyrightText: 2014-2022 Godot Engine contributors
// SPDX-FileCopyrightText: 2007-2014 Juan Linietsky, Ariel Manzur
//
// SPDX-License-Identifier: MIT

#ifndef BAKED_LIGHTMAP_H
#define BAKED_LIGHTMAP_H

#include "multimesh_instance.h"
#include "scene/3d/light.h"
#include "scene/3d/lightmap.h"
#include "scene/3d/visual_instance.h"

class BakedLightmapData : public Resource {
    GDCLASS(BakedLightmapData, Resource);
    RES_BASE_EXTENSION("lmbake")

public:
    BakedLightmapData();
    ~BakedLightmapData() override;

    RID get_rid() const override;

    AABB get_bounds() const;
    void set_bounds(const AABB& new_bounds);
    Transform get_cell_space_transform() const;
    void set_cell_space_transform(const Transform& new_transform);
    int get_cell_subdiv() const;
    void set_cell_subdiv(int new_cell_subdiv);
    float get_energy() const;
    void set_energy(float new_energy);
    bool is_interior() const;
    void set_interior(bool new_interior);
    PoolVector<uint8_t> get_octree() const;
    void set_octree(const PoolVector<uint8_t>& new_octree);

    void add_user(
        const NodePath& node_path,
        const Ref<Resource>& texture,
        int slice_index,
        const Rect2& uv_rect,
        int subindex
    );
    void clear_users();
    int get_user_count() const;
    Ref<Resource> get_user_lightmap(int subindex) const;
    int get_user_lightmap_slice(int subindex) const;
    Rect2 get_user_lightmap_uv_rect(int subindex) const;
    int get_user_instance(int subindex) const;
    NodePath get_user_path(int subindex) const;

    void clear_data();

protected:
    static void _bind_methods();

private:
    RID baked_light;
    AABB bounds;
    float energy;
    bool interior;
    int cell_subdiv;
    Transform cell_space_xform;

    struct User {
        NodePath node_path;
        struct {
            Ref<Texture> single;
            Ref<TextureLayered> layered;
        } lightmap;
        int lightmap_slice;
        Rect2 lightmap_uv_rect;
        int instance_index;
    };

    Vector<User> users;

    Array _get_user_data() const;
    void _set_user_data(const Array& new_user_data);
};

class BakedLightmap : public VisualInstance {
    GDCLASS(BakedLightmap, VisualInstance);

public:
    enum BakeError {
        BAKE_ERROR_OK,
        BAKE_ERROR_NO_SAVE_PATH,
        BAKE_ERROR_NO_MESHES,
        BAKE_ERROR_CANT_CREATE_IMAGE,
        BAKE_ERROR_LIGHTMAP_SIZE,
        BAKE_ERROR_INVALID_MESH,
        BAKE_ERROR_USER_ABORTED,
        BAKE_ERROR_NO_LIGHTMAPPER,
        BAKE_ERROR_NO_ROOT,
    };

    enum BakeQuality {
        BAKE_QUALITY_LOW,
        BAKE_QUALITY_MEDIUM,
        BAKE_QUALITY_HIGH,
        BAKE_QUALITY_ULTRA
    };

    enum EnvironmentMode {
        ENVIRONMENT_MODE_DISABLED,
        ENVIRONMENT_MODE_SCENE,
        ENVIRONMENT_MODE_CUSTOM_SKY,
        ENVIRONMENT_MODE_CUSTOM_COLOR
    };

    struct BakeStepUD {
        LightMapper::BakeStepFunc func;
        void* ud;
        float from_percent;
        float to_percent;
    };

    struct LightsFound {
        Transform xform;
        Light* light;
    };

    struct MeshesFound {
        Transform xform;
        NodePath node_path;
        int32_t subindex;
        Ref<Mesh> mesh;
        int32_t lightmap_scale;
        Vector<Ref<Material>> overrides;
        bool cast_shadows;
        bool generate_lightmap;
    };

    static LightMapper::BakeStepFunc bake_step_function;
    static LightMapper::BakeStepFunc bake_substep_function;
    static LightMapper::BakeEndFunc bake_end_function;

    BakedLightmap();

    AABB get_aabb() const override;
    PoolVector<Face3> get_faces(uint32_t p_usage_flags) const override;

    BakeQuality get_bake_quality() const;
    void set_bake_quality(BakeQuality new_bake_quality);
    float get_bias() const;
    void set_bias(float new_bias);
    int get_bounces() const;
    void set_bounces(int new_bounces);
    float get_bounce_indirect_energy() const;
    void set_bounce_indirect_energy(float new_bounce_indirect_energy);

    float get_capture_cell_size() const;
    void set_capture_cell_size(float new_capture_cell_size);
    bool get_capture_enabled() const;
    void set_capture_enabled(bool new_capture_enabled);
    float get_capture_propagation() const;
    void set_capture_propagation(float new_capture_propagation);
    BakeQuality get_capture_quality() const;
    void set_capture_quality(BakeQuality new_capture_quality);

    float get_default_texels_per_unit() const;
    void set_default_texels_per_unit(float new_default_texels_per_unit);

    Color get_environment_custom_color() const;
    void set_environment_custom_color(const Color& new_environment_custom_color);
    float get_environment_custom_energy() const;
    void set_environment_custom_energy(float new_environment_custom_energy);
    Ref<Sky> get_environment_custom_sky() const;
    void set_environment_custom_sky(const Ref<Sky>& new_environment_custom_sky);
    Vector3 get_environment_custom_sky_rotation_degrees() const;
    void set_environment_custom_sky_rotation_degrees(const Vector3& new_environment_custom_sky_rotation_degrees);
    Color get_environment_min_light() const;
    void set_environment_min_light(const Color& new_environment_min_light);
    EnvironmentMode get_environment_mode() const;
    void set_environment_mode(EnvironmentMode new_environment_mode);

    Vector3 get_extents() const;
    void set_extents(const Vector3& new_extents);
    bool is_generate_atlas_enabled() const;
    void set_generate_atlas(bool new_generate_atlas_enabled);

    String get_image_path() const;
    void set_image_path(const String& new_image_path);
    Ref<BakedLightmapData> get_light_data() const;
    void set_light_data(const Ref<BakedLightmapData>& new_light_data);

    int get_max_atlas_size() const;
    void set_max_atlas_size(int new_max_atlas_size);
    bool is_using_denoiser() const;
    void set_use_denoiser(bool new_using_denoiser);
    bool is_using_hdr() const;
    void set_use_hdr(bool new_using_hdr);
    bool is_using_color() const;
    void set_use_color(bool new_using_color);

    BakeError bake(Node* from_node, String data_save_path = "");

protected:
    static void _bind_methods();
    void _notification(int what);
    void _validate_property(PropertyInfo& property) const override;

private:
    BakeQuality bake_quality;
    float bias;
    int bounces;
    float bounce_indirect_energy;
    float default_texels_per_unit;
    Vector3 extents;
    bool generate_atlas;
    int max_atlas_size;
    bool use_denoiser;
    bool use_hdr;
    bool use_color;

    Color environment_custom_color;
    float environment_custom_energy;
    Ref<Sky> environment_custom_sky;
    Vector3 environment_custom_sky_rotation_degrees;
    EnvironmentMode environment_mode;
    Color environment_min_light;

    float capture_cell_size;
    bool capture_enabled;
    float capture_propagation;
    BakeQuality capture_quality;

    String image_path; // Deprecated property.

    Ref<BakedLightmapData> light_data;

    void _assign_lightmaps();
    void _clear_lightmaps();
    Vector2i _compute_lightmap_size(const MeshesFound& p_mesh) const;

    void _get_material_images(
        const MeshesFound& found_meshes,
        LightMapper::MeshData& mesh_data,
        Vector<Ref<Texture>>& albedo_textures,
        Vector<Ref<Texture>>& emission_textures
    );
    Ref<Image> _get_irradiance_from_sky(
        const Ref<Sky>& sky,
        float energy,
        const Vector2i& size
    );
    Ref<Image> _get_irradiance_map(Ref<Environment> environment, Vector2i size);

    void _find_meshes_and_lights(
        Node* at_node,
        Vector<MeshesFound>& meshes_found,
        Vector<LightsFound>& lights_found
    );

    void _save_image(String& r_base_path, Ref<Image> image, bool use_srgb
    ) const;

    static bool _lightmap_bake_step_function(
        float completion,
        const String& text,
        void* user_data,
        bool refresh
    );
};

VARIANT_ENUM_CAST(BakedLightmap::BakeError);
VARIANT_ENUM_CAST(BakedLightmap::BakeQuality);
VARIANT_ENUM_CAST(BakedLightmap::EnvironmentMode);

#endif // BAKED_LIGHTMAP_H
