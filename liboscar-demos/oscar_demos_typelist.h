#pragma once

#include <liboscar-demos/bookofshaders/book_of_shaders_widget.h>

#include <liboscar-demos/learnopengl/advanced_lighting/logl_bloom_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_deferred_shading_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_gamma_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_hdr_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_normal_mapping_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_parallax_mapping_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_point_shadows_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_shadow_mapping_widget.h>
#include <liboscar-demos/learnopengl/advanced_lighting/logl_ssao_widget.h>
#include <liboscar-demos/learnopengl/advanced_opengl/logl_blending_widget.h>
#include <liboscar-demos/learnopengl/advanced_opengl/logl_cubemaps_widget.h>
#include <liboscar-demos/learnopengl/advanced_opengl/logl_face_culling_widget.h>
#include <liboscar-demos/learnopengl/advanced_opengl/logl_framebuffers_widget.h>
#include <liboscar-demos/learnopengl/getting_started/logl_coordinate_systems_widget.h>
#include <liboscar-demos/learnopengl/getting_started/logl_hello_triangle_widget.h>
#include <liboscar-demos/learnopengl/getting_started/logl_texturing_widget.h>
#include <liboscar-demos/learnopengl/guest/logl_csm_widget.h>
#include <liboscar-demos/learnopengl/lighting/logl_basic_lighting_widget.h>
#include <liboscar-demos/learnopengl/lighting/logl_lighting_maps_widget.h>
#include <liboscar-demos/learnopengl/lighting/logl_multiple_lights_widget.h>
#include <liboscar-demos/learnopengl/pbr/logl_pbr_diffuse_irradiance_widget.h>
#include <liboscar-demos/learnopengl/pbr/logl_pbr_lighting_widget.h>
#include <liboscar-demos/learnopengl/pbr/logl_pbr_lighting_textured_widget.h>
#include <liboscar-demos/learnopengl/pbr/logl_pbr_specular_irradiance_widget.h>
#include <liboscar-demos/learnopengl/pbr/logl_pbr_specular_irradiance_textured_widget.h>

#include <liboscar-demos/cookiecutter_screen.h>
#include <liboscar-demos/custom_widgets_widget.h>
#include <liboscar-demos/drawing_test_widget.h>
#include <liboscar-demos/frustum_culling_widget.h>
#include <liboscar-demos/hittest_widget.h>
#include <liboscar-demos/im_gui_demo_widget.h>
#include <liboscar-demos/im_guizmo_demo_widget.h>
#include <liboscar-demos/im_plot_demo_widget.h>
#include <liboscar-demos/mandelbrot_widget.h>
#include <liboscar-demos/mesh_gen_test_widget.h>
#include <liboscar-demos/sub_mesh_demo.h>

#include <liboscar/utilities/typelist.h>

namespace osc
{
    using OscarDemosTypelist = Typelist<
        BookOfShadersWidget,

        LOGLBloomWidget,
        LOGLDeferredShadingWidget,
        LOGLGammaWidget,
        LOGLHDRWidget,
        LOGLNormalMappingWidget,
        LOGLParallaxMappingWidget,
        LOGLPointShadowsWidget,
        LOGLShadowMappingWidget,
        LOGLSSAOWidget,

        LOGLBlendingWidget,
        LOGLCubemapsWidget,
        LOGLFaceCullingWidget,
        LOGLFramebuffersWidget,

        LOGLCoordinateSystemsWidget,
        LOGLHelloTriangleWidget,
        LOGLTexturingWidget,

        LOGLCSMWidget,

        LOGLBasicLightingWidget,
        LOGLLightingMapsWidget,
        LOGLMultipleLightsWidget,

        LOGLPBRDiffuseIrradianceWidget,
        LOGLPBRLightingWidget,
        LOGLPBRLightingTexturedWidget,
        LOGLPBRSpecularIrradianceWidget,
        LOGLPBRSpecularIrradianceTexturedWidget,

        CookiecutterScreen,
        CustomWidgetsWidget,
        DrawingTestWidget,
        FrustumCullingWidget,
        HittestWidget,
        ImGuiDemoWidget,
        ImPlotDemoWidget,
        ImGuizmoDemoWidget,
        MandelbrotWidget,
        MeshGenTestWidget,
        SubMeshDemo>;
}
