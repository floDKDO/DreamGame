#pragma once

//#include "RAII_SDL3/surface.h"

#include <GL/glew.h> //TODO : à supprimer
#include <string>
#include <variant>

//TODO : à supprimer
//struct TextureInfo
//{
//	bool should_have_mipmaps_ = true;
//	GLenum target_ = GL_TEXTURE_2D;
//	GLuint gl_id_ = 0; //valeur retournée par la fonction glCreateTextures()
//	GLuint texture_unit_ = 0;
//};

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
enum class WrappingMode : int32_t
{
	CLAMP_TO_EDGE = 33071,
	MIRRORED_REPEAT = 33648,
	REPEAT = 10497
};

struct SamplingParameters
{
	Filter mag_filter_ = Filter::LINEAR;
	Filter min_filter_ = Filter::NEAREST_MIPMAP_LINEAR;
	WrappingMode wrap_s_ = WrappingMode::REPEAT;
	WrappingMode wrap_t_ = WrappingMode::REPEAT;
	WrappingMode wrap_r_ = WrappingMode::REPEAT;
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

//TODO : voir pour l'ordre des champs
struct Texture
{
	//TextureInfo info_; //TODO : à commenter ? (mettre dans GLTexture ?)
	SamplingParameters sampling_params_;
	TextureType type_ = TextureType::TEXTURE_2D; //TODO : soit placer autre part, soit utiliser les designated initializers de C++20
	
	//TODO : mettre dans une struct ?
	int original_width_ = 0;
	int original_height_ = 0;
	int original_channels_ = 4; //TODO : n'est pour l'instant pas utilisé par TextTexture
	bool should_have_mipmaps_ = true;

	std::variant<ImageTexture, CubemapTexture, TextTexture> specific_info_;
};