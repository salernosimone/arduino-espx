#pragma once
#include <esp_camera.h>

namespace espx::camx {
    /**
     * Apply windowing to sensor
     * (crop + resize)
     */
     template<class Camx>
    class CropResize {
    public:
        struct {
            uint16_t dx;
            uint16_t dy;
            uint16_t ww;
            uint16_t wh;
            uint16_t ow;
            uint16_t oh;
        } config;

        /**
         *
         */
        CropResize(Camx *cam) {
            this->cam = cam;
            config.dx = 0;
            config.dy = 0;
            config.ww = 0;
            config.wh = 0;
            config.ow = 0;
            config.oh = 0;
        }

        /**
         * Apply windowing
         */
        bool operator()() const {
            sensor_t *s = esp_camera_sensor_get();
            const framesize_t size = s->status.framesize;

            // only works with QCIF, SVGA, UXGA
            if (size != FRAMESIZE_CIF && size != FRAMESIZE_SVGA && size != FRAMESIZE_UXGA) {
                ESP_LOGE("CropResize", "Only works with CIF, SVGA and UXGA resolutions");
                return false;
            }

            uint8_t mode = 0;

            if (size == FRAMESIZE_SVGA)
                mode = 1;
            else if (size == FRAMESIZE_CIF)
                mode = 2;

            ESP_LOGI("CropResize", "Config: offset=%d, %d, window=%d, %d, output=%d, %d", config.dx, config.dy, config.ww, config.wh, config.ow, config.oh);

            if (ESP_OK == s->set_res_raw(s, 0, 0, 0, 0, config.dx, config.dy, config.ww, config.wh, config.ow, config.oh, false, false)) {
                cam->resolution.width = config.ow;
                cam->resolution.height = config.oh;

                return true;
            }

            ESP_LOGE("CropResize", "sensor->set_res_raw() failed");

            return false;
        }

        /**
         * Set offset.
         * If < 1, interpret as percent
         * @param x
         * @param y
         */
        void origin(float x, float y) {
            if (x < 1) {
                x *= cam->resolution.width;
                y *= cam->resolution.height;
            }

            config.dx = round4(x);
            config.dy = round4(y);
        }

        /**
         * Set offset.
         * If < 1, interpret as percent
         * @param x
         * @param y
         */
        void area(float w, float h) {
            if (w < 1) {
                w *= cam->resolution.width;
                h *= cam->resolution.height;
            }

            // make x/y multiples of 4
            config.ww = config.ow = round4(w);
            config.wh = config.oh = round4(h);
        }

        /**
         * Apply scaling
         * @param s
         */
        void scale(float s) {
            if (s <= 0 || s > 1) {
                ESP_LOGE("CropResize", "scale MUST be between 0 (excl.) and 1 (incl.)");
                return;
            }

            if (!config.ww || !config.wh) {
                ESP_LOGE("CropResize", "you MUST set area() before scale!");
                return;
            }

            config.ow = s * config.ww;
            config.oh = s * config.wh;
        }

    protected:
        Camx *cam;

        inline uint16_t round4(uint16_t x) {
            return (x >> 2) << 2;
        }
    };
}
