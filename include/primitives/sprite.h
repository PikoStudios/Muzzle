#ifndef MUZZLE_PRIMITIVE_SPRITE_H
#define MUZZLE_PRIMITIVE_SPRITE_H

#include "../backend.h"
#include "core/applet.h"
#include "core/tint.h"
#include "core/vector.h"

// TODO: More formats, but for now the basics are good enough
typedef enum
{
	SPRITE_FORMAT_RGBA8 = GL_RGBA8,
	SPRITE_FORMAT_RGBA32F = GL_RGBA32F
} mz_sprite_format;

typedef enum
{
	SPRITE_WRAPPING_MODE_REPEAT = GL_REPEAT,
	SPRITE_WRAPPING_MODE_MIRRORED_REPEAT = GL_MIRRORED_REPEAT,
	SPRITE_WRAPPING_MODE_CLAMP_TO_EDGE = GL_CLAMP_TO_EDGE
} mz_sprite_wrapping_mode;

typedef enum
{
	SPRITE_FILTER_MODE_NEAREST = GL_NEAREST,
	SPRITE_FILTER_MODE_LINEAR = GL_LINEAR
} mz_sprite_filter_mode;

typedef enum
{
	SPRITE_FLIP_ORIENTATION_VERTICAL = 0,
	SPRITE_FLIP_ORIENTATION_HORIZONTAL
} mz_sprite_flip_orientation;

typedef struct mz_sprite
{
	uint32_t width;
	uint32_t height;
	GLuint _id;
	GLuint _format;
} mz_sprite;

// Sprite Batches are Muzzle's interface for sampler2DArray, only use this if you are using a custom shader that requires sampler2DArray
typedef struct mz_sprite_batch
{
	uint32_t width;
	uint32_t height;
	uint32_t size;
	GLuint id;
} mz_sprite_batch;

MZ_API mz_sprite mz_load_sprite(const char* filepath);
MZ_API mz_sprite mz_create_sprite(uint32_t width, uint32_t height, mz_sprite_wrapping_mode wrapping_mode, mz_sprite_filter_mode min_filter, mz_sprite_filter_mode mag_filter, mz_sprite_format format, void* data);
MZ_API void mz_unload_sprite(mz_sprite* data);

MZ_API mz_sprite_batch mz_load_sprite_batch(const char** filepaths, size_t size);
MZ_API void mz_unload_sprite_batch(mz_sprite_batch* batch);
MZ_API void mz_bind_sprite_batch(mz_applet* applet, mz_sprite_batch* batch, uint8_t texture_unit);

MZ_API void mz_bind_sprite(mz_applet* applet, mz_sprite* data, uint8_t texture_unit);

MZ_API void mz_update_sprite_u8(const mz_sprite* sprite, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const uint8_t* data);
MZ_API void mz_update_sprite_f32(const mz_sprite* sprite, uint32_t x, uint32_t y, uint32_t width, uint32_t height, const float* data);
MZ_API size_t mz_read_sprite_pixels(mz_sprite* data, unsigned char* out, size_t out_len);

// TODO: Add scale and rotation as parameters
MZ_API void mz_draw_sprite(mz_applet* applet, mz_sprite* data, float x, float y, mz_tint tint);
MZ_API void mz_draw_sprite_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, mz_tint tint);

MZ_API void mz_draw_sprite_scaled(mz_applet* applet, mz_sprite* data, float x, float y, float scale, mz_tint tint);
MZ_API void mz_draw_sprite_scaled_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, float scale, mz_tint tint);

MZ_API void mz_draw_sprite_resized(mz_applet* applet, mz_sprite* data, float x, float y, uint32_t width, uint32_t height, mz_tint tint);
MZ_API void mz_draw_sprite_resized_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, uint32_t width, uint32_t height, mz_tint tint);

MZ_API void mz_draw_sprite_flipped(mz_applet* applet, mz_sprite* data, float x, float y, mz_sprite_flip_orientation orientation, mz_tint tint);
MZ_API void mz_draw_sprite_flipped_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, mz_sprite_flip_orientation orientation, mz_tint tint);

MZ_API void mz_draw_sprite_flipped_scaled(mz_applet* applet, mz_sprite* data, float x, float y, float scale, mz_sprite_flip_orientation orientation, mz_tint tint);
MZ_API void mz_draw_sprite_flipped_scaled_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, float scale, mz_sprite_flip_orientation orientation, mz_tint tint);


MZ_API void mz_draw_sprite_flipped_resized(mz_applet* applet, mz_sprite* data, float x, float y, uint32_t width, uint32_t height, mz_sprite_flip_orientation orientation, mz_tint tint);
MZ_API void mz_draw_sprite_flipped_resized_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, uint32_t width, uint32_t height, mz_sprite_flip_orientation orientation, mz_tint tint);

MZ_API void mz_draw_sprite_rotated(mz_applet* applet, mz_sprite* data, float x, float y, float rotation, mz_tint tint);
MZ_API void mz_draw_sprite_rotated_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, float rotation, mz_tint tint);

MZ_API void mz_draw_sprite_rotated_scaled(mz_applet* applet, mz_sprite* data, float x, float y, float scale, float rotation, mz_tint tint);
MZ_API void mz_draw_sprite_rotated_scaled_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, float scale, float rotation, mz_tint tint);

MZ_API void mz_draw_sprite_rotated_resized(mz_applet* applet, mz_sprite* data, float x, float y, uint32_t width, uint32_t height, float rotation, mz_tint tint);
MZ_API void mz_draw_sprite_rotated_resized_vec2(mz_applet* applet, mz_sprite* data, mz_vec2 pos, uint32_t width, uint32_t height, float rotation, mz_tint tint);


#endif // MUZZLE_PRIMITIVE_SPRITE_H
