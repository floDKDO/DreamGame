#include "source.h"
#include "buffer.h"
#include "Resource/resource_manager.h"

#include <iostream>

namespace al
{

Source::Source(std::size_t buffer_al_id, bool loop)
	: buffer_al_id_(buffer_al_id), size_(1)
{
	properties_.loop_ = loop;
	init();
}

Source::Source(std::size_t buffer_al_id, glm::vec3 position, bool loop)
	: buffer_al_id_(buffer_al_id), size_(1)
{
	properties_.loop_ = loop;
	properties_.position_ = position;
	init();
}

Source::Source(Source&& source)
	: al_id_(source.al_id_), buffer_al_id_(source.buffer_al_id_), properties_(source.properties_), size_(source.size_)
{
	source.size_ = 0;
}

Source& Source::operator=(Source&& source)
{
	if(this == &source)
	{
		return *this;
	}

	destroy();

	al_id_ = source.al_id_;
	buffer_al_id_ = source.buffer_al_id_;
	properties_ = source.properties_;
	size_ = source.size_;

	source.size_ = 0;
	return *this;
}

Source::~Source()
{
	destroy();
	size_ = 0;
}

void Source::init()
{
	alGenSources(size_, &al_id_);

	Buffer* buffer = resource::get_al_buffer(buffer_al_id_);
	alSourcei(al_id_, AL_BUFFER, buffer->get_al_id());

	//valeurs par défaut
	alSourcef(al_id_, AL_GAIN, properties_.gain_);
	alSourcef(al_id_, AL_PITCH, properties_.pitch_);
	alSourcef(al_id_, AL_ROLLOFF_FACTOR, properties_.rolloff_factor_);
	alSource3f(al_id_, AL_VELOCITY, properties_.velocity_.x, properties_.velocity_.y, properties_.velocity_.z);
	alSourcei(al_id_, AL_LOOPING, properties_.loop_ ? AL_TRUE : AL_FALSE);
	alSourcef(al_id_, AL_REFERENCE_DISTANCE, properties_.reference_distance_);
	alSourcef(al_id_, AL_MAX_DISTANCE, properties_.max_distance_);
	alSource3f(al_id_, AL_POSITION, properties_.position_.x, properties_.position_.y, properties_.position_.z);
}

void Source::play() const
{
	alSourcePlay(al_id_);
}

void Source::destroy() const
{
	if(size_ != 0)
	{
		alSourceStop(al_id_);
		alSourcei(al_id_, AL_BUFFER, NULL);
		alDeleteSources(size_, &al_id_);
	}
}

void Source::set_gain(float value)
{
	properties_.gain_ = value;
	alSourcef(al_id_, AL_GAIN, properties_.gain_);
}

void Source::set_pitch(float value)
{
	properties_.pitch_ = value;
	alSourcef(al_id_, AL_PITCH, properties_.pitch_);
}

void Source::set_rolloff_factor(float value)
{
	properties_.rolloff_factor_ = value;
	alSourcef(al_id_, AL_ROLLOFF_FACTOR, properties_.rolloff_factor_);
}

void Source::set_velocity(glm::vec3 value)
{
	properties_.velocity_ = value;
	alSource3f(al_id_, AL_VELOCITY, properties_.velocity_.x, properties_.velocity_.y, properties_.velocity_.z);
}

void Source::set_reference_distance(float value)
{
	properties_.reference_distance_ = value;
	alSourcef(al_id_, AL_REFERENCE_DISTANCE, properties_.reference_distance_);
}

void Source::set_max_distance(float value)
{
	properties_.max_distance_ = value;
	alSourcef(al_id_, AL_MAX_DISTANCE, properties_.max_distance_);
}

void Source::set_position(glm::vec3 value)
{
	properties_.position_ = value;
	alSource3f(al_id_, AL_POSITION, properties_.position_.x, properties_.position_.y, properties_.position_.z);
}

void Source::change_buffer(std::string_view path)
{
	buffer_al_id_ = resource::add_al_buffer(path);
	Buffer* buffer = resource::get_al_buffer(buffer_al_id_);
	alSourceStop(al_id_);
	alSourcei(al_id_, AL_BUFFER, buffer->get_al_id());
}

}