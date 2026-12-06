#pragma once

//#include "Logging/logging.h"

#include <unordered_map>

template <typename Tid, typename Tres>
class Resources;

//"hack" pour rendre la variable "global_id_" commune à toutes les instances de la class template "Resources" mais sans pour autant la rendre globale à tout le code
struct GlobalId
{
	template <typename Tid, typename Tres>
	friend class Resources;

	public:
		static std::size_t get()
		{
			return global_id_;
		}

	private:
		inline static std::size_t global_id_ = 0ULL;
};

template <typename Tid, typename Tres>
class Resources
{
	public:
		std::size_t insert_resource(Tid resource_id, Tres&& resource)
		{
			auto p = resources_.insert(std::make_pair(resource_id, std::move(resource)));
			if(!p.second)
			{
				//récupérer la clef associée à la valeur qui a fait échouer l'insertion dans resources_
				for(auto& [key, value] : ids_) //TODO : mettre ce code dans une fonction "utils"
				{
					if(value == (p.first)->first) //Existe forcément
					{
						return key;
					}
				}
				return constants::undefined_resource_id_;
			}
			else
			{
				ids_.insert({GlobalId::global_id_, resource_id});
				return GlobalId::global_id_++;
			}
		}

		Tres* get_resource(std::size_t id)
		{
			if(ids_.count(id))
			{
				if(Tid resource_id = ids_.at(id); resources_.count(resource_id))
				{
					return &resources_.at(resource_id);
				}
			}
			//logging::log("get_resource() returned nullptr!", logging::Severity::WARNING); //TODO
			return nullptr;
		}

		std::unordered_map<Tid, Tres>& get_all_resources()
		{
			return resources_;
		}

		std::unordered_map<std::size_t, Tid>& get_all_ids()
		{
			return ids_;
		}

		void clear()
		{
			resources_.clear();
			ids_.clear();
		}

	private:
		std::unordered_map<Tid, Tres> resources_;
		std::unordered_map<std::size_t, Tid> ids_;
};

//spécialisation pour les ressources qui ont un std::size_t en clef
template <typename Tres>
class Resources<std::size_t, Tres>
{
	public:
		std::size_t insert_resource(Tres&& resource)
		{
			auto p = resources_.insert(std::make_pair(GlobalId::global_id_, std::move(resource)));
			if(!p.second)
			{
				return (p.first)->first; //retourner la clef déjà existante
			}
			else
			{
				return GlobalId::global_id_++;
			}
		}

		Tres* get_resource(std::size_t id)
		{
			if(resources_.count(id))
			{
				return &resources_.at(id);
			}
			else
			{
				//logging::log("get_resource() returned nullptr!", logging::Severity::WARNING); //TODO
				return nullptr;
			}
		}

		std::unordered_map<std::size_t, Tres>& get_all_resources()
		{
			return resources_;
		}

		void clear()
		{
			resources_.clear();
		}

	private:
		std::unordered_map<std::size_t, Tres> resources_;
};