\
        // Simple OBS plugin: FlashBeat
        // Note: This code is a minimal example and may require adaptation depending on OBS headers version and platform.

        #include <obs-module.h>
        #include <graphics/graphics.h>
        #include <util/dstr.h>
        #include <cstring>
        #include <cmath>

        OBS_DECLARE_MODULE()
        OBS_MODULE_USE_DEFAULT_LOCALE("flashbeat", "en-US")

        static const char *flashbeat_get_name(void *unused)
        {
            UNUSED_PARAMETER(unused);
            return "Flash Beat (microphone reactive)";
        }

        struct flashbeat_data {
            obs_source_t *source;
            float threshold;
            float flash_time; // seconds remaining
            float flash_duration; // seconds
            float alpha;
        };

        static void *flashbeat_create(obs_data_t *settings, obs_source_t *source)
        {
            auto *d = (flashbeat_data*)bzalloc(sizeof(flashbeat_data));
            d->source = source;
            d->threshold = (float)obs_data_get_double(settings, "threshold");
            if (d->threshold <= 0.0f) d->threshold = 0.2f;
            d->flash_duration = (float)obs_data_get_double(settings, "duration");
            if (d->flash_duration <= 0.0f) d->flash_duration = 0.08f;
            d->flash_time = 0.0f;
            d->alpha = 0.8f;
            return d;
        }

        static void flashbeat_destroy(void *data)
        {
            bfree(data);
        }

        static obs_properties_t *flashbeat_properties(void *data)
        {
            obs_properties_t *props = obs_properties_create();
            obs_property_t *p;
            p = obs_properties_add_float(props, "threshold", "RMS Threshold", 0.01, 1.0, 0.01);
            obs_property_float_set_suffix(p, "");
            p = obs_properties_add_float(props, "duration", "Flash duration (s)", 0.01, 1.0, 0.01);
            obs_property_float_set_suffix(p, "s");
            return props;
        }

        // Audio filter callback - called when audio is available
        static void flashbeat_audio(void *data, struct obs_source_audio *audio)
        {
            flashbeat_data *d = (flashbeat_data*)data;
            if (!audio || audio->frames == 0)
                return;

            // Compute simple RMS across first channel (mono/multi)
            const float *pcm = audio->data[0];
            if (!pcm) return;
            long samples = (long)audio->frames;
            double sum = 0.0;
            for (long i = 0; i < samples; ++i) {
                double s = pcm[i];
                sum += s * s;
            }
            double rms = sqrt(sum / samples);

            if (rms >= d->threshold) {
                d->flash_time = d->flash_duration;
            }
        }

        static void flashbeat_tick(void *data, float seconds)
        {
            flashbeat_data *d = (flashbeat_data*)data;
            if (d->flash_time > 0.0f) {
                d->flash_time -= seconds;
                if (d->flash_time < 0.0f) d->flash_time = 0.0f;
            }
        }

        static void flashbeat_render(void *data, gs_effect_t *effect)
        {
            UNUSED_PARAMETER(effect);
            flashbeat_data *d = (flashbeat_data*)data;
            if (d->flash_time <= 0.0f)
                return;

            // compute alpha easing
            float t = d->flash_time / d->flash_duration;
            float a = d->alpha * t; // fade out
            if (a <= 0.0f) return;

            // Draw a full-screen rectangle with blending
            gs_reset_blend_state();
            gs_enable_blending(true);
            gs_blend_function(GS_BLEND_SRC_ALPHA, GS_BLEND_ONE_MINUS_SRC_ALPHA);

            gs_effect_t *solid = obs_get_base_effect(OBS_EFFECT_SOLID);
            gs_eparam_t *color = gs_effect_get_param_by_name(solid, "color");
            vec4 c;
            vec4_set(&c, 1.0f, 1.0f, 1.0f, a);
            gs_effect_set_vec4(color, &c);

            while (gs_effect_loop(solid, "Solid")) {
                gs_draw_sprite(nullptr, 0, obs_source_get_width(d->source), obs_source_get_height(d->source));
            }

            gs_enable_blending(false);
        }

        static struct obs_source_info flashbeat_info = {
            .id = "flashbeat_source",
            .type = OBS_SOURCE_TYPE_INPUT,
            .output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_AUDIO,
            .get_name = flashbeat_get_name,
            .create = flashbeat_create,
            .destroy = flashbeat_destroy,
            .video_render = flashbeat_render,
            .video_tick = flashbeat_tick,
            .filter_audio = flashbeat_audio,
            .get_properties = flashbeat_properties,
        };

        bool obs_module_load(void)
        {
            obs_register_source(&flashbeat_info);
            blog(LOG_INFO, "FlashBeat plugin loaded");
            return true;
        }
