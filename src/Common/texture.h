#pragma once

//#include "RAII_SDL3/surface.h"

#include <string>
#include <variant>

//les valeurs viennent de glTF
enum class Filter : int32_t
{
	NEAREST = 9728,
	LINEAR = 9729,
	NEAREST_MIPMAP_NEAREST = 9984,
	LINEAR_MIPMAP_NEAREST = 9985,
	NEAREST_MIPMAP_LINEAR = 9986,
	LINEAR_MIPMAP_LINEAR = 9987
};

//les valeurs viennent de glTF
enum class WrapMode : int32_t
{
	CLAMP_TO_EDGE = 33071,
	MIRRORED_REPEAT = 33648,
	REPEAT = 10497
};

struct SamplingParams
{
	Filter mag_filter_ = Filter::LINEAR;
	Filter min_filter_ = Filter::NEAREST_MIPMAP_LINEAR;
	WrapMode wrap_s_ = WrapMode::REPEAT;
	WrapMode wrap_t_ = WrapMode::REPEAT;
	WrapMode wrap_r_ = WrapMode::REPEAT;
};

struct ImageTexture
{
	std::string path_; //si vide (= valeur initiale), alors c'est un "embedded glTF"
	unsigned char* pixels_ = nullptr; //devra être libéré avec stbi_image_free()
};

struct CubemapTexture
{
	//Toutes les ImageTextures ont la même width et height
	ImageTexture back_;
	ImageTexture bottom_;
	ImageTexture front_;
	ImageTexture left_;
	ImageTexture right_;
	ImageTexture top_;
};

struct TextTexture
{
	void* pixels_ = nullptr;

	//sdl::Surface surface_; //TODO
	//std::size_t font_id_;
};

//Ne vient pas de glTF
enum class TextureType
{
	TEXTURE_2D, //valeur par défaut
	TEXTURE_CUBE_MAP
};

//Ne vient pas de glTF
enum class TextureKind
{
	COLOR, //valeur par défaut
	DEPTH,
	//STENCIL, //on ne peut pas attacher un stencil buffer seul à un framebuffer
	DEPTH_STENCIL
};

struct TextureInfo
{
	int original_width_ = 0;
	int original_height_ = 0;
	int original_channels_ = 4; //TODO : n'est pour l'instant pas utilisé par TextTexture
	bool should_have_mipmaps_ = true;
};

struct Texture
{
	TextureType type_ = TextureType::TEXTURE_2D; //TODO : soit placer autre part, soit utiliser les designated initializers de C++20
	TextureKind kind_ = TextureKind::COLOR;
	TextureInfo info_;
	SamplingParams sampling_params_;

	std::variant<std::monostate, ImageTexture, CubemapTexture, TextTexture> specific_info_;
	//attention, si on ne donne aucun type explicite à specific_info_, c'est le premier type qui est choisi ! D'où l'ajout de std::monostate pour ne pas prendre ImageTexture par défaut
	//les textures d'un FBO utilisent le type std::monostate
};