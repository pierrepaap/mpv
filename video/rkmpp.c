/*
 * This file is part of mpv.
 *
 * mpv is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * mpv is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with mpv.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <libavutil/hwcontext.h>

#include "common/common.h"
#include "hwdec.h"

// Standalone AV_HWDEVICE_TYPE_RKMPP device creator (ffmpeg-rockchip).
// No mpv VO interop registers an RKMPP device, so without this the
// non-copying hwdec=rkmpp path cannot obtain a device and falls back to
// software. Mirrors the create_standalone pattern of drmprime/cuda/vaapi.
static struct AVBufferRef *rkmpp_create_standalone(MP_UNUSED struct mpv_global *global,
        MP_UNUSED struct mp_log *log,
        MP_UNUSED struct hwcontext_create_dev_params *params)
{
    AVBufferRef *ref = NULL;
    // rkmpp_device_create() ignores the device string (NULL = defaults).
    av_hwdevice_ctx_create(&ref, AV_HWDEVICE_TYPE_RKMPP, NULL, NULL, 0);
    return ref;
}

const struct hwcontext_fns hwcontext_fns_rkmpp = {
    .av_hwdevice_type = AV_HWDEVICE_TYPE_RKMPP,
    .create_dev = rkmpp_create_standalone,
};
