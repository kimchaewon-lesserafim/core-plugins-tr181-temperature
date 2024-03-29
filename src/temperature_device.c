/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2023 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#include "dm_tr181-temperature.h"
#include "tr181-temperature.h"

#define ME "tmp_dev"

bool tempsensor_device_exists(const char* device_name) {
    SAH_TRACEZ_IN(ME);
    bool retval = false;
    amxc_string_t path;
    struct stat s_dev = {0};

    amxc_string_init(&path, 0);

    when_str_empty(device_name, exit);
    when_not_null(strchr(device_name, '/'), exit);

    amxc_string_setf(&path, "%s/%s", get_default_path(), device_name);
    if(stat(amxc_string_get(&path, 0), &s_dev) == 0) {
        retval = true;
    }
exit:
    amxc_string_clean(&path);
    SAH_TRACEZ_OUT(ME);
    return retval;
}

int32_t probe_tempsensor(const char* name, int32_t scaling_parameter) {
    SAH_TRACEZ_IN(ME);
    int32_t temp = get_bad_temp() * scaling_parameter;
    amxc_string_t sensor_path;
    FILE* temp_file = NULL;
    int i = 0;
    int matched_val = 0;

    amxc_string_init(&sensor_path, 0);

    when_str_empty_trace(name, exit, ERROR, "Could not read temp sensor value");

    amxc_string_setf(&sensor_path, "%s/%s/%s", get_default_path(), name, TEMP_VAL);

    temp_file = fopen(amxc_string_get(&sensor_path, 0), "r");
    if(temp_file == NULL) {
        SAH_TRACEZ_ERROR(ME, "Failed to open temperature file of %s. Err message: %s", name, strerror(errno));
        goto exit;
    }

    matched_val = fscanf(temp_file, "%d", &temp);
    while(!feof(temp_file)) {
        i = fscanf(temp_file, "%d", &temp);
        if(i > matched_val) {
            matched_val = i;
        }
    }

    if(matched_val < 1) {
        SAH_TRACEZ_ERROR(ME, "No temperature value could be read");
    }
    fclose(temp_file);
exit:
    amxc_string_clean(&sensor_path);
    SAH_TRACEZ_OUT(ME);
    return temp / scaling_parameter;
}