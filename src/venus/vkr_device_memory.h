/*
 * Copyright 2020 Google LLC
 * SPDX-License-Identifier: MIT
 */

#ifndef VKR_DEVICE_MEMORY_H
#define VKR_DEVICE_MEMORY_H

#include "vkr_common.h"

struct gbm_bo;
struct vkr_mtl_shm;

struct vkr_device_memory {
   struct vkr_object base;

   struct vkr_device *device;

   bool might_export;

   uint32_t property_flags;
   uint32_t valid_fd_types;

   /* gbm bo backing non-external mappable memory */
   struct gbm_bo *gbm_bo;

   /* udmabuf backing non-external mappable memory */
   int udmabuf_fd;

   /* Metal buffer backed by POSIX shared memory */
   struct vkr_mtl_shm *mtl_shm;

   uint64_t allocation_size;
   uint32_t memory_type_index;

   bool exported;

   /* AOK-Workstation: for vkr_aok_mem_each (/proc/ish/gpu_memory) */
   struct list_head aok_link;
   uint32_t aok_ctx_id;
   char aok_program[32];
   bool aok_imported;
   atomic_uint aok_images, aok_buffers;
   atomic_uint aok_width, aok_height, aok_format, aok_usage;
};
VKR_DEFINE_OBJECT_CAST(device_memory, VK_OBJECT_TYPE_DEVICE_MEMORY, VkDeviceMemory)

void
vkr_context_init_device_memory_dispatch(struct vkr_context *ctx);

void
vkr_device_memory_release(struct vkr_device_memory *mem);

/* AOK-Workstation: what is bound to the memory, for the list. */
struct vkr_image;
void
vkr_device_memory_note_image(struct vkr_device_memory *mem, const struct vkr_image *image);
void
vkr_device_memory_note_buffer(struct vkr_device_memory *mem);

bool
vkr_device_memory_export_blob(struct vkr_device_memory *mem,
                              uint64_t blob_size,
                              uint32_t blob_flags,
                              struct virgl_context_blob *out_blob);

#endif /* VKR_DEVICE_MEMORY_H */
