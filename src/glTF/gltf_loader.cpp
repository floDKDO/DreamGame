#include "gltf_loader.h"
#include "gltf_utils.h"
#include "node.h"
#include "Common/constants.h"
#include "Common/utils.h"
#include "Logging/logging.h"
#include "Resource/resource_manager.h"

#include <tinygltf/tiny_gltf_v3.h>

namespace
{

glm::vec3 get_node_position(const tg3_node& node_tg3);
glm::quat get_node_rotation(const tg3_node& node_tg3);
glm::vec3 get_node_scale(const tg3_node& node_tg3);
std::unique_ptr<gltf::Node> get_node(std::string_view path, glm::mat4 parent_matrix, const tg3_model& model_tg3, const tg3_node& node_tg3);
uint64_t get_attributes_count(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
Vertices get_vertices(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
Vertices get_aabb_vertices(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
Transform get_transform(const tg3_node& node_tg3);
std::size_t get_mesh(std::string_view path, const tg3_model& model_tg3, const tg3_node& node_tg3);
std::size_t get_aabb_mesh(std::string_view file_name, Mesh::Info mesh_info, int32_t mesh_index);
std::optional<tg3_accessor> get_accessor_from_attribute(std::string_view attribute, const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
glm::vec3 get_min_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
glm::vec3 get_max_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
AABBInfo get_aabb(std::string_view path, const tg3_model& model_tg3, const tg3_node& node_tg3);
std::size_t get_material(const tg3_model& model_tg3);
std::vector<std::size_t> get_materials(const tg3_model& model_tg3); //TODO : retourner un seul material car je ne gère pas les meshes qui possèdent plusieurs primitives (idem que get_texture()) 
std::vector<std::size_t> get_textures(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3); //TODO : inutilisée pour l'instant car je ne gère pas les meshes qui possèdent plusieurs primitives
std::size_t get_texture(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
std::size_t get_texture2(const tg3_model& model_tg3, int32_t texture_index);
std::vector<GLushort> get_ebo_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3);
std::vector<glm::vec4> get_vec4_color_attribute(const tg3_model& model_tg3, const tg3_str_int_pair& attribute_tg3);

}


namespace gltf
{

void print_info(std::string_view path, const tg3_model& model_tg3)
{
	std::string path_str = std::string(path);

	std::cout << std::endl;
	logging::log("**** Info on the glTF file ****", logging::Severity::DEBUG);
	logging::log("- General information: ", logging::Severity::DEBUG);

	logging::log("    - File name: " + path_str, logging::Severity::DEBUG);
	logging::log("    - The file contains " + std::to_string(model_tg3.scenes->nodes_count) + " root node(s).", logging::Severity::DEBUG);
	logging::log("    - There are " + std::to_string(model_tg3.scenes_count) + " scene(s), " + std::to_string(model_tg3.nodes_count) + " node(s), "
		+ std::to_string(model_tg3.meshes_count) + " mesh(es), " + std::to_string(model_tg3.materials_count) + " material(s), " + std::to_string(model_tg3.accessors_count) + " accessor(s), "
		+ std::to_string(model_tg3.buffer_views_count) + " buffer view(s), " + std::to_string(model_tg3.buffers_count) + " buffer(s), "
		+ std::to_string(model_tg3.textures_count) + " texture(s), " + std::to_string(model_tg3.samplers_count) + " sampler(s) and " + std::to_string(model_tg3.images_count) + " image(s).", logging::Severity::DEBUG);

	logging::log("- File content: ", logging::Severity::DEBUG);
	logging::log("    - Node(s) and mesh(es): ", logging::Severity::DEBUG);
	std::vector<std::string> attributes_name;
	for(uint32_t i = 0; i < model_tg3.nodes_count; ++i)
	{
		tg3_node node_tg3 = model_tg3.nodes[i];
		std::string node_name = node_tg3.name.len > 0 ? " (" + std::string(node_tg3.name.data) + ")" : "";
		logging::log("        - Node " + std::to_string(i) + node_name + ": ", logging::Severity::DEBUG);

		if(node_tg3.ext.extras != nullptr)
		{
			const tg3_kv_pair* extras_tg3 = node_tg3.ext.extras->object_data;
			if(extras_tg3->key.len > 0 && extras_tg3->value.string_val.len > 0)
			{
				logging::log("           .Extras: <\"" + std::string(extras_tg3->key.data) + "\": \"" + std::string(extras_tg3->value.string_val.data) + "\">", logging::Severity::DEBUG);
			}
		}

		logging::log("           .Mesh: " + std::to_string(node_tg3.mesh), logging::Severity::DEBUG);
		logging::log("           .Transformation: ", logging::Severity::DEBUG);
		logging::log("             .Rotation:    (" + std::to_string(node_tg3.rotation[0]) + ", " + std::to_string(node_tg3.rotation[1])
			+ ", " + std::to_string(node_tg3.rotation[2]) + ", " + std::to_string(node_tg3.rotation[3]) + ")", logging::Severity::DEBUG);
		logging::log("             .Scale:       (" + std::to_string(node_tg3.scale[0]) + ", " + std::to_string(node_tg3.scale[1])
			+ ", " + std::to_string(node_tg3.scale[2]) + ")", logging::Severity::DEBUG);
		logging::log("             .Translation: (" + std::to_string(node_tg3.translation[0]) + ", " + std::to_string(node_tg3.translation[1])
			+ ", " + std::to_string(node_tg3.translation[2]) + ")", logging::Severity::DEBUG);

		if(node_tg3.mesh != -1)
		{
			tg3_mesh mesh_tg3 = model_tg3.meshes[node_tg3.mesh];
			logging::log("        - Mesh " + std::to_string(model_tg3.nodes->mesh) + ": ", logging::Severity::DEBUG);
			for(uint32_t j = 0; j < mesh_tg3.primitives_count; ++j)
			{
				tg3_primitive primitive_tg3 = mesh_tg3.primitives[j];
				logging::log("           .Primitive " + std::to_string(j) + ": ", logging::Severity::DEBUG);
				logging::log("             .Attributes: ", logging::Severity::DEBUG);
				for(uint32_t k = 0; k < primitive_tg3.attributes_count; k++)
				{
					const tg3_str_int_pair attribute_tg3 = primitive_tg3.attributes[k];
					if(attribute_tg3.key.len > 0)
					{
						std::string attribute_name(attribute_tg3.key.data);
						logging::log("               " + attribute_name + " = " + std::to_string(attribute_tg3.value), logging::Severity::DEBUG);
						attributes_name.push_back(attribute_name);
					}
				}
				logging::log("             .Indices: " + std::to_string(primitive_tg3.indices), logging::Severity::DEBUG);
			}
		}
	}

	logging::log("    - Material(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.materials_count; ++i)
	{
		tg3_material material_tg3 = model_tg3.materials[i];
		std::string material_name = material_tg3.name.len > 0 ? " (" + std::string(material_tg3.name.data) + ")" : "";
		logging::log("        - Material " + std::to_string(i) + material_name + ": ", logging::Severity::DEBUG);
		std::string alpha_mode = material_tg3.alpha_mode.len > 0 ? material_tg3.alpha_mode.data : "OPAQUE";
		logging::log("           .Alpha mode = " + alpha_mode, logging::Severity::DEBUG);
		tg3_pbr_metallic_roughness pbr_metallic_roughness_tg3 = material_tg3.pbr_metallic_roughness;
		double base_color_factor[4];
		for(std::size_t j = 0ULL; j < 4ULL; ++j)
		{
			base_color_factor[j] = pbr_metallic_roughness_tg3.base_color_factor[j];
		}
		logging::log("           .Base color factor = (" + std::to_string(base_color_factor[0]) + ", " + std::to_string(base_color_factor[1])
			+ ", " + std::to_string(base_color_factor[2]) + ", " + std::to_string(base_color_factor[3]) + ")", logging::Severity::DEBUG);
		tg3_texture_info texture_info_tg3 = pbr_metallic_roughness_tg3.base_color_texture;
		logging::log("           .Base color texture (index = " + std::to_string(texture_info_tg3.index) + ", texCoord = " + std::to_string(texture_info_tg3.tex_coord) + ")", logging::Severity::DEBUG);
	}

	logging::log("    - Accessor(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.accessors_count; ++i)
	{
		tg3_accessor accessor_tg3 = model_tg3.accessors[i];
		std::string attribute_name = i < attributes_name.size() ? " (" + attributes_name[i] + ")" : " ";
		logging::log("        - Accessor " + std::to_string(i) + attribute_name +  ": ", logging::Severity::DEBUG);
		logging::log("           .Buffer view (index = " + std::to_string(accessor_tg3.buffer_view) + ", offset = " + std::to_string(accessor_tg3.byte_offset) + ")", logging::Severity::DEBUG);
		logging::log("           .Type = " + get_type_str(accessor_tg3.type) + ", count = " + std::to_string(accessor_tg3.count) + ", component type = "
			+ get_component_type_str(accessor_tg3.component_type), logging::Severity::DEBUG);
	}

	logging::log("    - Buffer view(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.buffer_views_count; ++i)
	{
		tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[i];
		logging::log("        - Buffer view " + std::to_string(i) + ": ", logging::Severity::DEBUG);
		logging::log("           .Buffer indice = " + std::to_string(buffer_view_tg3.buffer), logging::Severity::DEBUG);
		logging::log("           .Length = " + std::to_string(buffer_view_tg3.byte_length) + ", offset = " + std::to_string(buffer_view_tg3.byte_offset) + ", target = "
			+ get_target_str(buffer_view_tg3.target), logging::Severity::DEBUG);
	}

	logging::log("    - Buffer(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.buffers_count; ++i)
	{
		tg3_buffer buffer_tg3 = model_tg3.buffers[i];
		logging::log("        - Buffer " + std::to_string(i) + ": ", logging::Severity::DEBUG);
		logging::log("           .Length = " + std::to_string(buffer_tg3.data.count), logging::Severity::DEBUG);
	}

	logging::log("    - Texture(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.textures_count; ++i)
	{
		tg3_texture texture_tg3 = model_tg3.textures[i];
		logging::log("        - Texture " + std::to_string(i) + ": ", logging::Severity::DEBUG);
		logging::log("           .Source = " + std::to_string(texture_tg3.source) + ", sampler = " + std::to_string(texture_tg3.sampler), logging::Severity::DEBUG);
	}

	logging::log("    - Sampler(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.samplers_count; ++i)
	{
		tg3_sampler sampler_tg3 = model_tg3.samplers[i];
		logging::log("        - Sampler " + std::to_string(i) + ": ", logging::Severity::DEBUG);
		logging::log("           .MagFilter = " + get_filter_str(sampler_tg3.mag_filter) + ", minFilter = " + get_filter_str(sampler_tg3.min_filter)
			+ ", wrapS = " + get_wrap_str(sampler_tg3.wrap_s) + ", wrapT = " + get_wrap_str(sampler_tg3.wrap_t), logging::Severity::DEBUG);
	}

	logging::log("    - Image(s): ", logging::Severity::DEBUG);
	for(uint32_t i = 0; i < model_tg3.images_count; ++i)
	{
		tg3_image image_tg3 = model_tg3.images[i];
		logging::log("        - Image " + std::to_string(i) + ": ", logging::Severity::DEBUG);
		if(image_tg3.uri.len > 0)
		{
			logging::log("           .URI (Data URI: " + utils::get_string_from_bool(bool(tg3_is_data_uri(image_tg3.uri.data, image_tg3.uri.len))) + ") = " + std::string(image_tg3.uri.data), logging::Severity::DEBUG);
		}
		else if(image_tg3.buffer_view != -1)
		{
			logging::log("           .Buffer view = " + std::to_string(image_tg3.buffer_view), logging::Severity::DEBUG);
			if(image_tg3.mime_type.len > 0)
			{
				logging::log("           .Mime type = " + std::string(image_tg3.mime_type.data), logging::Severity::DEBUG);
			}
		}
	}

	logging::log("*********************************************************************************************", logging::Severity::DEBUG);
	std::cout << std::endl;
	std::cout << std::endl;
}

void open(std::string_view path, tg3_model& model_tg3, tg3_error_stack& error_stack_tg3)
{
	std::string path_str = std::string(path);
	if(path_str.find(constants::models_path_) == std::string::npos)
	{
		logging::log("The glTF file '" + path_str + "' is not a model. Exiting!", logging::Severity::CRITICAL);
		exit(EXIT_FAILURE);
	}

	tg3_parse_options options_tg3;
	tg3_parse_options_init(&options_tg3);
	tg3_error_stack_init(&error_stack_tg3);

	if(tg3_parse_file(&model_tg3, &error_stack_tg3, path_str.c_str(), uint32_t(path_str.size()), &options_tg3) != TG3_OK)
	{
		for(uint32_t i = 0; i < error_stack_tg3.count; i++)
		{
			tg3_error_entry error_entry_tg3 = error_stack_tg3.entries[i];
			std::string str = error_entry_tg3.message ? error_entry_tg3.message : "(null)";
			logging::log("**TG3 Error** => severity: " + std::to_string(int(error_entry_tg3.severity)) + ", message: " + str, logging::Severity::CRITICAL);

			if(error_entry_tg3.code == TG3_ERR_FILE_NOT_FOUND || error_entry_tg3.code == TG3_ERR_FILE_READ)
			{
				logging::log("Exiting the program because the file \"" + path_str + "\" does not exist or could not be read!", logging::Severity::CRITICAL);
				exit(EXIT_FAILURE);
			}
		}
	}

	//print_info(path, model_tg3);
}

void close(tg3_model& model_tg3, tg3_error_stack& error_stack_tg3)
{
	tg3_error_stack_free(&error_stack_tg3);
	tg3_model_free(&model_tg3);
}

std::unique_ptr<Node> get_root_node(std::string_view path, const tg3_model& model_tg3)
{
	if(model_tg3.scenes_count > 1)
	{
		logging::log("Number of scenes > 1 not handled", logging::Severity::WARNING);
	}

	tg3_scene scene_tg3 = model_tg3.scenes[0];
	int32_t root_node_index = scene_tg3.nodes[0];
	tg3_node root_node_tg3 = model_tg3.nodes[root_node_index];

	return get_node(path, glm::mat4(1.0f), model_tg3, root_node_tg3); //les root nodes n'ont pas de parent donc ont une matrice identitée pour leur parent_matrix
}

Model load_gltf_file(std::string_view path)
{
	tg3_model model_tg3;
	tg3_error_stack error_stack_tg3;
	open(path, model_tg3, error_stack_tg3);
	std::unique_ptr<Node> root_node = get_root_node(path, model_tg3);
	close(model_tg3, error_stack_tg3);
	return Model(std::move(root_node));
}

}

namespace
{

template <glm::length_t L>
std::vector<glm::vec<L, float>> get_float_vec_attribute(const tg3_model& model_tg3, const tg3_str_int_pair& attribute_tg3)
{
	using vector_type = std::vector<glm::vec<L, float>>;

	tg3_accessor accessor_tg3 = model_tg3.accessors[attribute_tg3.value];
	tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[accessor_tg3.buffer_view];
	tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];

	std::size_t component_type_size = gltf::get_component_type_size(accessor_tg3.component_type);

	uint64_t stride = buffer_view_tg3.byte_stride != 0 ? buffer_view_tg3.byte_stride : sizeof(vector_type::value_type);
	vector_type attribute_vector;

	for(uint64_t i = buffer_view_tg3.byte_offset + accessor_tg3.byte_offset; i < buffer_view_tg3.byte_offset + buffer_view_tg3.byte_length; i += stride)
	{
		vector_type::value_type attribute(0.0f);
		for(uint64_t j = 0ULL; j < component_type_size * vector_type::value_type::length(); j += component_type_size)
		{
			uint32_t attribute_ieee754 = 0U; //uint32_t car un float fait 32 bits (tous les attributs contiennent des composants de type GL_FLOAT)
			for(uint64_t k = 0ULL; k < component_type_size; k += sizeof(uint8_t))
			{
				attribute_ieee754 |= uint32_t(buffer_tg3.data.data[i + j + k] << k * 8); //8 pour convertir les octets en bits
			}
			GLfloat attribute_float = utils::ieee754_to_float(attribute_ieee754);
			uint64_t component = j / component_type_size;
			attribute[component % L] = attribute_float;
		}
		attribute_vector.push_back(attribute);
	}
	return attribute_vector;
}

glm::vec3 get_node_position(const tg3_node& node_tg3)
{
	if(node_tg3.has_matrix)
	{
		return utils::get_translation_from_model_matrix(gltf::get_mat4_from_1d_matrix(node_tg3.matrix));
	}
	else
	{
		return glm::vec3(node_tg3.translation[0], node_tg3.translation[1], node_tg3.translation[2]);
	}
}

glm::quat get_node_rotation(const tg3_node& node_tg3)
{
	if(node_tg3.has_matrix)
	{
		return utils::get_rotation_from_model_matrix(gltf::get_mat4_from_1d_matrix(node_tg3.matrix));
	}
	else
	{
		return glm::quat(float(node_tg3.rotation[3]), float(node_tg3.rotation[0]), float(node_tg3.rotation[1]), float(node_tg3.rotation[2])); //ordre glTF = (x, y, z, w), ordre glm::quat = (w, x, y, z)
	}
}

glm::vec3 get_node_scale(const tg3_node& node_tg3)
{
	if(node_tg3.has_matrix)
	{
		return utils::get_scale_from_model_matrix(gltf::get_mat4_from_1d_matrix(node_tg3.matrix));
	}
	else
	{
		return glm::vec3(node_tg3.scale[0], node_tg3.scale[1], node_tg3.scale[2]);
	}
}

std::unique_ptr<gltf::Node> get_node(std::string_view path, glm::mat4 parent_matrix, const tg3_model& model_tg3, const tg3_node& node_tg3)
{
	std::string node_name;
	if(node_tg3.name.len > 0U)
	{
		node_name = std::string(node_tg3.name.data);
	}

	bool is_empty_node = node_tg3.children_count >= 1U && node_tg3.mesh == -1;
	std::unique_ptr<gltf::Node> node = std::make_unique<gltf::Node>(std::string_view(node_name), gltf::Node::Info{get_transform(node_tg3), parent_matrix,
		is_empty_node ? constants::undef_res_id_ : get_mesh(path, model_tg3, node_tg3),
		is_empty_node ? AABBInfo{constants::undef_res_id_, std::nullopt} : get_aabb(path, model_tg3, node_tg3)}
	);

	if(is_empty_node)
	{
		node->set_empty_node();
	}
	for(uint32_t i = 0U; i < node_tg3.children_count; ++i)
	{
		node->add_child(get_node(path, node->get_model_matrix(), model_tg3, model_tg3.nodes[node_tg3.children[i]]));
	}
	return node;
}

//count devrait être égal pour tous les attributs donc on peut prendre le count de l'attribut [0]
uint64_t get_attributes_count(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	if(primitive_tg3.attributes_count > 0U)
	{
		return model_tg3.accessors[primitive_tg3.attributes[0].value].count;
	}
	else
	{
		return 0ULL;
	}
}

Vertices get_vertices(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	Vertices vertices(get_attributes_count(model_tg3, primitive_tg3));

	for(uint32_t i = 0U; i < primitive_tg3.attributes_count; i++)
	{
		tg3_str_int_pair attribute_tg3 = primitive_tg3.attributes[i];
		std::string attribute_name_str;
		if(attribute_tg3.key.len > 0U)
		{
			attribute_name_str = std::string(attribute_tg3.key.data);
		}

		if(attribute_name_str == gltf::position_primitive_attribute_str_) //vec3 de float
		{
			vertices.add_position_attributes(get_float_vec_attribute<3>(model_tg3, attribute_tg3));
		}
		else if(attribute_name_str == gltf::normal_primitive_attribute_str_) //vec3 de float
		{
			vertices.add_normal_attributes(get_float_vec_attribute<3>(model_tg3, attribute_tg3));
		}
		else if(attribute_name_str.find(gltf::texcoord_primitive_attribute_str_) != std::string::npos) //vec2
		{
			vertices.add_texcoord_attributes(get_float_vec_attribute<2>(model_tg3, attribute_tg3));
		}
		else if(attribute_name_str.find(gltf::color_primitive_attribute_str_) != std::string::npos) //vec3 ou vec4
		{
			tg3_accessor accessor_tg3 = model_tg3.accessors[attribute_tg3.value];
			if(gltf::get_type_str(accessor_tg3.type) == "VEC3")
			{
				vertices.add_color_attributes(gltf::vec3_to_vec4_colors(get_float_vec_attribute<3>(model_tg3, attribute_tg3)));
			}
			else if(gltf::get_type_str(accessor_tg3.type) == "VEC4")
			{
				vertices.add_color_attributes(get_vec4_color_attribute(model_tg3, attribute_tg3));
			}
		}
		else
		{
			logging::log("In get_vertices(), the requested attribute does not exist!", logging::Severity::WARNING);
		}
	}
	return vertices;
}

Vertices get_aabb_vertices(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	glm::vec3 min_values = get_min_values(model_tg3, primitive_tg3);
	glm::vec3 max_values = get_max_values(model_tg3, primitive_tg3);

	std::vector<glm::vec3> position_attributes //ex du rubix cube avec la face verte au-dessus et la face rouge face à nous
	{
		//face bleue
		glm::vec3(min_values.x, min_values.y, max_values.z), //0 : coin inférieur gauche
		glm::vec3(max_values.x, min_values.y, max_values.z), //1 : coin inférieur droite
		glm::vec3(min_values.x, min_values.y, min_values.z), //2 : coin supérieur gauche
		glm::vec3(max_values.x, min_values.y, min_values.z), //3 : coin supérieur droite

		//face verte
		glm::vec3(min_values.x, max_values.y, max_values.z), //4 : coin inférieur gauche
		glm::vec3(max_values.x, max_values.y, max_values.z), //5 : coin inférieur droite
		glm::vec3(min_values.x, max_values.y, min_values.z), //6 : coin supérieur gauche
		glm::vec3(max_values.x, max_values.y, min_values.z)  //7 : coin supérieur droite
	};

	Vertices vertices(position_attributes.size());
	vertices.add_position_attributes(position_attributes);
	return vertices;
}

Transform get_transform(const tg3_node& node_tg3)
{
	Transform transform;
	transform.position_ = get_node_position(node_tg3);
	transform.rotation_ = get_node_rotation(node_tg3);
	transform.scale_ = get_node_scale(node_tg3);
	return transform;
}

std::size_t get_mesh(std::string_view path, const tg3_model& model_tg3, const tg3_node& node_tg3)
{
	int32_t mesh_index = node_tg3.mesh;
	std::size_t res_id = constants::undef_res_id_;
	if(mesh_index != -1)
	{
		tg3_mesh mesh_tg3 = model_tg3.meshes[mesh_index];
		if(mesh_tg3.primitives_count > 1U)
		{
			logging::log("Number of primitives > 1 not handled", logging::Severity::WARNING);
		}

		tg3_primitive primitive_tg3 = mesh_tg3.primitives[0];
		std::vector<GLushort> ebo_values = get_ebo_values(model_tg3, primitive_tg3);
		Vertices vertices = get_vertices(model_tg3, primitive_tg3);

		//int32_t material_index = primitive_tg3.material;
		std::size_t material_res_id = get_material(model_tg3);

		res_id = resource::add_mesh(path, Mesh::Info{ebo_values, vertices, material_res_id, GLenum(primitive_tg3.mode)}, mesh_index);

		/*if(model_tg3.textures_count > 0U)
		{
			std::size_t texture_res_id = get_texture(model_tg3, primitive_tg3); //TODO : à supprimer
			res_id = resource::add_mesh(path, Mesh::Info{ebo_values, vertices, texture_res_id, material_res_id, GLenum(primitive_tg3.mode)}, mesh_index);
		}
		else
		{
			res_id = resource::add_mesh(path, Mesh::Info{ebo_values, vertices, constants::undef_res_id_, material_res_id, GLenum(primitive_tg3.mode)}, mesh_index); //TODO : pas ouf de définir nous-même constants::undef_res_id_ pour dire qu'il n'y a pas de texture
		}*/
		return res_id;
	}
	std::string node_name = (node_tg3.name.len > 0U) ? std::string(node_tg3.name.data) : "";
	logging::log("get_mesh(): the node \"" + node_name + "\" does not have a mesh", logging::Severity::NOTICE);
	return res_id; //cas où le node ne possède pas de mesh
}

std::size_t get_aabb_mesh(std::string_view file_name, Mesh::Info mesh_info, int32_t mesh_index)
{
	return resource::add_aabb_mesh(file_name, mesh_info, mesh_index);
}

std::optional<tg3_accessor> get_accessor_from_attribute(std::string_view attribute, const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	if(attribute != gltf::position_primitive_attribute_str_ && attribute != gltf::normal_primitive_attribute_str_
	&& attribute.find(gltf::texcoord_primitive_attribute_str_) != std::string_view::npos
	&& attribute.find(gltf::color_primitive_attribute_str_) != std::string_view::npos)
	{
		logging::log("get_accessor_from_attribute() returned std::nullopt!", logging::Severity::CRITICAL);
		return std::nullopt;
	}

	for(uint32_t i = 0U; i < primitive_tg3.attributes_count; i++)
	{
		tg3_str_int_pair attribute_tg3 = primitive_tg3.attributes[i];
		std::string attribute_name_str;
		if(attribute_tg3.key.len > 0U)
		{
			attribute_name_str = std::string(attribute_tg3.key.data);
		}

		if(attribute_name_str == attribute)
		{
			return model_tg3.accessors[attribute_tg3.value];
		}
	}
	logging::log("get_accessor_from_attribute() returned std::nullopt!", logging::Severity::WARNING);
	return std::nullopt;
}

glm::vec3 get_min_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	tg3_accessor accessor_tg3 = get_accessor_from_attribute(gltf::position_primitive_attribute_str_, model_tg3, primitive_tg3).value(); //je suis assuré que la méthode retourne quelque chose car "POSITION" est un attribut qui existe donc osef de tester l'optional
	glm::vec3 min_values(0.0f);
	if(accessor_tg3.min_values_count > 0U)
	{
		const double* min_values_ptr = accessor_tg3.min_values;
		min_values = glm::vec3(min_values_ptr[0], min_values_ptr[1], min_values_ptr[2]);
	}
	return min_values;
}

glm::vec3 get_max_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	tg3_accessor accessor_tg3 = get_accessor_from_attribute(gltf::position_primitive_attribute_str_, model_tg3, primitive_tg3).value(); //je suis assuré que la méthode retourne quelque chose car "POSITION" est un attribut qui existe donc osef de tester l'optional
	glm::vec3 max_values(0.0f);
	if(accessor_tg3.max_values_count > 0U)
	{
		const double* max_values_ptr = accessor_tg3.max_values;
		max_values = glm::vec3(float(max_values_ptr[0]), float(max_values_ptr[1]), float(max_values_ptr[2]));
	}
	return max_values;
}

AABBInfo get_aabb(std::string_view path, const tg3_model& model_tg3, const tg3_node& node_tg3)
{
	int32_t mesh_index = node_tg3.mesh;
	if(mesh_index != -1)
	{
		tg3_mesh mesh_tg3 = model_tg3.meshes[mesh_index];
		if(mesh_tg3.primitives_count > 1U)
		{
			logging::log("Number of primitives > 1 not handled", logging::Severity::WARNING);
		}

		tg3_primitive primitive_tg3 = mesh_tg3.primitives[0];
		Vertices vertices = get_aabb_vertices(model_tg3, primitive_tg3);

		//ex du rubix cube avec la face verte au-dessus et la face rouge face à nous
		std::vector<GLushort> ebo_values = //CCW
		{
			0, 1, 4, 5, 4, 1, //face rouge
			6, 2, 0, 4, 6, 0, //face jaune
			7, 1, 3, 7, 5, 1, //face blanche
			3, 2, 6, 6, 7, 3, //face orange
			6, 4, 5, 7, 6, 5, //face verte
			0, 1, 2, 3, 2, 1  //face bleue
		};
		glm::vec3 min_values = get_min_values(model_tg3, primitive_tg3);
		glm::vec3 max_values = get_max_values(model_tg3, primitive_tg3);
		std::size_t res_id = get_aabb_mesh(path, Mesh::Info{ebo_values, vertices, constants::undef_res_id_, GLenum(primitive_tg3.mode)}, mesh_index); //TODO : pas ouf de définir nous-même constants::undef_res_id_ pour dire qu'il n'y a pas de texture

		//un AABB n'a pas de texture
		return {res_id, AABB(min_values, max_values)};
	}
	std::string node_name = (node_tg3.name.len > 0U) ? std::string(node_tg3.name.data) : "";
	logging::log("get_aabb() returned std::nullopt (the node \"" + node_name + "\" does not have a AABB)", logging::Severity::NOTICE);
	return {constants::undef_res_id_, std::nullopt}; //cas où le node ne possède pas de aabb
}

//récupère uniquement le material à l'indice 0
std::size_t get_material(const tg3_model& model_tg3)
{
	if(model_tg3.materials_count >= 1)
	{
		tg3_material material_tg3 = model_tg3.materials[0];
		std::string material_name = material_tg3.name.len > 0 ? " (" + std::string(material_tg3.name.data) + ")" : "";
		std::string alpha_mode = material_tg3.alpha_mode.len > 0 ? material_tg3.alpha_mode.data : "OPAQUE";
		tg3_pbr_metallic_roughness pbr_metallic_roughness_tg3 = material_tg3.pbr_metallic_roughness;
		double base_color_factor[4];
		for(std::size_t j = 0ULL; j < 4ULL; ++j)
		{
			base_color_factor[j] = pbr_metallic_roughness_tg3.base_color_factor[j];
		}
		glm::vec4 base_color_factor_vec(base_color_factor[0], base_color_factor[1], base_color_factor[2], base_color_factor[3]);
		tg3_texture_info texture_info_tg3 = pbr_metallic_roughness_tg3.base_color_texture;
		int32_t texture_index = texture_info_tg3.index;
		//int32_t texcoord_index = texture_info_tg3.tex_coord;
		std::size_t texture_res_id = texture_index != -1 ? get_texture2(model_tg3, texture_index) : constants::undef_res_id_; //TODO : à renommer
		std::cout << "TEXTURE RES ID: " << texture_res_id << ", " << texture_index << ", " << material_name << std::endl;
		return resource::add_material(Material{material_name, alpha_mode, base_color_factor_vec, texture_res_id});
	}
	else
	{
		return constants::undef_res_id_;
	}
}

std::vector<std::size_t> get_materials(const tg3_model& model_tg3)
{
	std::vector<std::size_t> material_res_ids;
	for(uint32_t i = 0U; i < model_tg3.materials_count; ++i)
	{
		tg3_material material_tg3 = model_tg3.materials[i];
		std::string material_name = material_tg3.name.len > 0 ? " (" + std::string(material_tg3.name.data) + ")" : "";
		std::string alpha_mode = material_tg3.alpha_mode.len > 0 ? material_tg3.alpha_mode.data : "OPAQUE";
		tg3_pbr_metallic_roughness pbr_metallic_roughness_tg3 = material_tg3.pbr_metallic_roughness;
		double base_color_factor[4];
		for(std::size_t j = 0ULL; j < 4ULL; ++j)
		{
			base_color_factor[j] = pbr_metallic_roughness_tg3.base_color_factor[j];
		}
		glm::vec4 base_color_factor_vec(base_color_factor[0], base_color_factor[1], base_color_factor[2], base_color_factor[3]);
		tg3_texture_info texture_info_tg3 = pbr_metallic_roughness_tg3.base_color_texture;
		int32_t texture_index = texture_info_tg3.index;
		//int32_t texcoord_index = texture_info_tg3.tex_coord;
		std::size_t texture_res_id = texture_index != -1 ? get_texture2(model_tg3, texture_index) : constants::undef_res_id_; //TODO : à renommer
		material_res_ids.push_back(resource::add_material(Material{material_name, alpha_mode, base_color_factor_vec, texture_res_id}));
	}
	return material_res_ids;
}

std::vector<std::size_t> get_textures(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	//TODO : à implémenter
	int32_t material_index = primitive_tg3.material;
	tg3_material material_tg3 = model_tg3.materials[material_index];
	tg3_texture_info texture_info_tg3 = material_tg3.pbr_metallic_roughness.base_color_texture;
	int32_t texture_index = texture_info_tg3.index;
	int32_t texcoord_index = texture_info_tg3.tex_coord;

	std::vector<std::size_t> texture_res_ids;
	for(uint32_t i = 0U; i < model_tg3.textures_count; ++i)
	{
		tg3_texture texture_tg3 = model_tg3.textures[i];
		tg3_image image_tg3 = model_tg3.images[texture_tg3.source];

		Texture mesh_texture;
		//mesh_texture.info_.texture_unit_ = i; //TODO

		ImageTexture& image_texture = std::get<ImageTexture>(mesh_texture.specific_info_); //un fichier glTF ne peut contenir que des textures "image" et non des textures "texte"
		if(image_tg3.buffer_view == -1)
		{
			std::string image_str;
			if(image_tg3.uri.len > 0U)
			{
				image_str = std::string(image_tg3.uri.data);
			}

			if(tg3_is_data_uri(image_tg3.uri.data, image_tg3.uri.len))
			{
				std::string image_data_base64 = image_str.substr(image_str.find(',') + 1); //+1 pour ne pas prendre la virgule
				std::string image_data_decoded = utils::base64_decode(image_data_base64.data(), image_data_base64.size());

				std::vector<unsigned char> image_data;
				image_data.reserve(image_data_base64.size());
				for(std::size_t j = 0ULL; j < image_data_decoded.size(); ++j)
				{
					image_data.push_back(image_data_decoded[j]);
				}
				image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
			}
			else
			{
				image_texture.path_ = std::string(constants::models_path_) + image_str;
				image_texture.pixels_ = utils::checked_stbi_load(image_texture.path_, mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
			}
		}
		else
		{
			tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[image_tg3.buffer_view];
			tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];
			std::vector<unsigned char> image_data;
			image_data.reserve(buffer_view_tg3.byte_length);

			//std::copy(buffer.data.data, buffer.data.data + buffer_view.byte_length, std::back_inserter(mesh_texture.image_data_)); //TODO : mieux que la boucle for suivante ?
			for(uint64_t j = 0ULL; j < buffer_view_tg3.byte_length; ++j)
			{
				image_data.push_back(buffer_tg3.data.data[buffer_view_tg3.byte_offset + j]);
			}
			image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
		}

		tg3_sampler sampler_tg3 = model_tg3.samplers[texture_tg3.sampler];
		mesh_texture.sampling_params_.min_filter_ = static_cast<Filter>(sampler_tg3.min_filter); //TODO : pas ouf
		mesh_texture.sampling_params_.mag_filter_ = static_cast<Filter>(sampler_tg3.mag_filter); //TODO : pas ouf
		mesh_texture.sampling_params_.wrap_s_ = static_cast<WrappingMode>(sampler_tg3.wrap_s); //TODO : pas ouf
		mesh_texture.sampling_params_.wrap_t_ = static_cast<WrappingMode>(sampler_tg3.wrap_t); //TODO : pas ouf

		texture_res_ids.push_back(resource::add_gl_texture(std::move(mesh_texture)));
	}
	return texture_res_ids;
}

//récupère uniquement la texture à l'indice 0
std::size_t get_texture(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	//TODO : à implémenter
	int32_t material_index = primitive_tg3.material;
	tg3_material material_tg3 = model_tg3.materials[material_index];
	tg3_str str_name_tg3 = material_tg3.name;
	tg3_str str_alpha_mode_tg3 = material_tg3.alpha_mode;
	tg3_pbr_metallic_roughness pbr_metallic_roughness_tg3 = material_tg3.pbr_metallic_roughness;
	double base_color_factor[4];
	for(int i = 0; i < 4; ++i)
	{
		base_color_factor[i] = pbr_metallic_roughness_tg3.base_color_factor[i];
	}
	tg3_texture_info texture_info_tg3 = pbr_metallic_roughness_tg3.base_color_texture;
	int32_t texture_index = texture_info_tg3.index;
	int32_t texcoord_index = texture_info_tg3.tex_coord;
	//tg3_texture texture_tg3 = model_tg3.textures[texture_index];
	int32_t accessor_index = -1;
	for(uint32_t i = 0; i < primitive_tg3.attributes_count; ++i)
	{
		tg3_str str_key_tg3 = primitive_tg3.attributes[i].key;
		if(str_key_tg3.len > 0)
		{
			std::string attribute_name(str_key_tg3.data);
			if(attribute_name.find(gltf::texcoord_primitive_attribute_str_) != std::string::npos && attribute_name[attribute_name.size() - 1] == texcoord_index)
			{
				accessor_index = primitive_tg3.attributes[i].value;
				break;
			}
		}
	}
	//resource::add_material(); //TODO

	tg3_texture texture_tg3 = model_tg3.textures[0]; //je récupère uniquement la texture à l'indice 0
	tg3_image image_tg3 = model_tg3.images[texture_tg3.source];

	Texture mesh_texture;
	//mesh_texture.info_.texture_unit_ = 0; //TODO

	ImageTexture& image_texture = std::get<ImageTexture>(mesh_texture.specific_info_); //un fichier glTF ne peut contenir que des textures "image" et non des textures "texte"
	if(image_tg3.buffer_view == -1)
	{
		std::string image_str;
		if(image_tg3.uri.len > 0U)
		{
			image_str = std::string(image_tg3.uri.data);
		}

		if(tg3_is_data_uri(image_tg3.uri.data, image_tg3.uri.len))
		{
			std::string image_data_base64 = image_str.substr(image_str.find(',') + 1); //+1 pour ne pas prendre la virgule
			std::string image_data_decoded = utils::base64_decode(image_data_base64.data(), image_data_base64.size());

			std::vector<unsigned char> image_data;
			image_data.reserve(image_data_base64.size());
			for(std::size_t j = 0ULL; j < image_data_decoded.size(); ++j)
			{
				image_data.push_back(image_data_decoded[j]);
			}
			image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
		}
		else
		{
			image_texture.path_ = std::string(constants::models_path_) + image_str;
			image_texture.pixels_ = utils::checked_stbi_load(image_texture.path_, mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
		}
	}
	else
	{
		tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[image_tg3.buffer_view];
		tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];
		std::vector<unsigned char> image_data;
		image_data.reserve(buffer_view_tg3.byte_length);

		//std::copy(buffer.data.data, buffer.data.data + buffer_view.byte_length, std::back_inserter(mesh_texture.image_data_)); //TODO : mieux que la boucle for suivante ?
		for(uint64_t j = 0ULL; j < buffer_view_tg3.byte_length; ++j)
		{
			image_data.push_back(buffer_tg3.data.data[buffer_view_tg3.byte_offset + j]);
		}
		image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
	}

	tg3_sampler sampler_tg3 = model_tg3.samplers[texture_tg3.sampler];
	mesh_texture.sampling_params_.min_filter_ = static_cast<Filter>(sampler_tg3.min_filter); //TODO : pas ouf
	mesh_texture.sampling_params_.mag_filter_ = static_cast<Filter>(sampler_tg3.mag_filter); //TODO : pas ouf
	mesh_texture.sampling_params_.wrap_s_ = static_cast<WrappingMode>(sampler_tg3.wrap_s); //TODO : pas ouf
	mesh_texture.sampling_params_.wrap_t_ = static_cast<WrappingMode>(sampler_tg3.wrap_t); //TODO : pas ouf

	return resource::add_gl_texture(std::move(mesh_texture));
}

std::size_t get_texture2(const tg3_model& model_tg3, int32_t texture_index)
{
	tg3_texture texture_tg3 = model_tg3.textures[texture_index];
	tg3_image image_tg3 = model_tg3.images[texture_tg3.source];
	std::string uri = image_tg3.uri.len > 0 ? image_tg3.uri.data : "";
	std::string name = image_tg3.name.len > 0 ? image_tg3.name.data : "";
	//std::cout << texture_index << ", " << name << ", " << uri << ", " << image_tg3.buffer_view << std::endl;

	Texture mesh_texture;
	//mesh_texture.info_.texture_unit_ = 0; //TODO

	ImageTexture& image_texture = std::get<ImageTexture>(mesh_texture.specific_info_); //un fichier glTF ne peut contenir que des textures "image" et non des textures "texte"
	if(image_tg3.buffer_view == -1)
	{
		std::string image_str;
		if(image_tg3.uri.len > 0U)
		{
			image_str = std::string(image_tg3.uri.data);
		}

		if(tg3_is_data_uri(image_tg3.uri.data, image_tg3.uri.len))
		{
			std::string image_data_base64 = image_str.substr(image_str.find(',') + 1); //+1 pour ne pas prendre la virgule
			std::string image_data_decoded = utils::base64_decode(image_data_base64.data(), image_data_base64.size());

			std::vector<unsigned char> image_data;
			image_data.reserve(image_data_base64.size());
			for(std::size_t j = 0ULL; j < image_data_decoded.size(); ++j)
			{
				image_data.push_back(image_data_decoded[j]);
			}
			image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
		}
		else
		{
			image_texture.path_ = std::string(constants::models_path_) + image_str;
			image_texture.pixels_ = utils::checked_stbi_load(image_texture.path_, mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
		}
	}
	else
	{
		tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[image_tg3.buffer_view];
		tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];
		std::vector<unsigned char> image_data;
		image_data.reserve(buffer_view_tg3.byte_length);

		//std::copy(buffer.data.data, buffer.data.data + buffer_view.byte_length, std::back_inserter(mesh_texture.image_data_)); //TODO : mieux que la boucle for suivante ?
		for(uint64_t j = 0ULL; j < buffer_view_tg3.byte_length; ++j)
		{
			image_data.push_back(buffer_tg3.data.data[buffer_view_tg3.byte_offset + j]);
		}
		image_texture.pixels_ = utils::checked_stbi_load_from_memory(image_data.data(), image_data.size(), mesh_texture.original_width_, mesh_texture.original_height_, mesh_texture.original_channels_);
	}

	tg3_sampler sampler_tg3 = model_tg3.samplers[texture_tg3.sampler];
	mesh_texture.sampling_params_.min_filter_ = static_cast<Filter>(sampler_tg3.min_filter); //TODO : pas ouf
	mesh_texture.sampling_params_.mag_filter_ = static_cast<Filter>(sampler_tg3.mag_filter); //TODO : pas ouf
	mesh_texture.sampling_params_.wrap_s_ = static_cast<WrappingMode>(sampler_tg3.wrap_s); //TODO : pas ouf
	mesh_texture.sampling_params_.wrap_t_ = static_cast<WrappingMode>(sampler_tg3.wrap_t); //TODO : pas ouf

	return resource::add_gl_texture(std::move(mesh_texture));
}

std::vector<GLushort> get_ebo_values(const tg3_model& model_tg3, const tg3_primitive& primitive_tg3)
{
	tg3_accessor accessor_tg3 = model_tg3.accessors[primitive_tg3.indices];
	tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[accessor_tg3.buffer_view];
	tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];

	std::vector<GLushort> ebo_values;
	ebo_values.reserve(accessor_tg3.count);

	for(uint64_t i = buffer_view_tg3.byte_offset; i < buffer_view_tg3.byte_offset + buffer_view_tg3.byte_length; i += sizeof(GLushort))
	{
		GLushort indice_value = (buffer_tg3.data.data[i + 1] << 8) | buffer_tg3.data.data[i]; //=> little-endian
		ebo_values.push_back(indice_value);
	}
	return ebo_values;
}

std::vector<glm::vec4> get_vec4_color_attribute(const tg3_model& model_tg3, const tg3_str_int_pair& attribute_tg3)
{
	tg3_accessor accessor_tg3 = model_tg3.accessors[attribute_tg3.value];
	std::string component_type_str = gltf::get_component_type_str(accessor_tg3.component_type);
	std::vector<glm::vec4> vec4_colors;

	if(component_type_str == "GL_FLOAT")
	{
		return get_float_vec_attribute<4>(model_tg3, attribute_tg3);
	}
	else
	{
		tg3_buffer_view buffer_view_tg3 = model_tg3.buffer_views[accessor_tg3.buffer_view];
		tg3_buffer buffer_tg3 = model_tg3.buffers[buffer_view_tg3.buffer];
		std::size_t component_type_size = gltf::get_component_type_size(accessor_tg3.component_type);

		if(component_type_str == "GL_UNSIGNED_BYTE")
		{
			for(uint64_t i = buffer_view_tg3.byte_offset + accessor_tg3.byte_offset; i < buffer_view_tg3.byte_offset + buffer_view_tg3.byte_length; i += 4 * sizeof(GLubyte)) //car sizeof(glm::vec4) != 4 * sizeof(sizeof(GLubyte))
			{
				glm::vec4 vec4_color(0.0f);
				for(uint64_t j = 0ULL; j < component_type_size * glm::vec4::length(); j += component_type_size)
				{
					uint8_t attribute_u8 = 0; //uint8_t car un unsigned short fait 8 bits
					for(uint64_t k = 0ULL; k < component_type_size; k += sizeof(uint8_t))
					{
						attribute_u8 |= uint8_t(buffer_tg3.data.data[i + j + k] << k * 8); //8 pour convertir octets en bits
					}
					GLfloat attribute_float = GLfloat(attribute_u8) / std::numeric_limits<GLubyte>::max(); //normalisation de la valeur de l'attribut
					uint64_t component = j / component_type_size;
					vec4_color[component % 4ULL] = attribute_float;
				}
				vec4_colors.push_back(vec4_color);
			}
		}
		else if(component_type_str == "GL_UNSIGNED_SHORT")
		{
			for(uint64_t i = buffer_view_tg3.byte_offset + accessor_tg3.byte_offset; i < buffer_view_tg3.byte_offset + buffer_view_tg3.byte_length; i += 4ULL * sizeof(GLushort)) //car sizeof(glm::vec4) != 4 * sizeof(sizeof(GLushort))
			{
				glm::vec4 vec4_color(0.0f);
				for(uint64_t j = 0ULL; j < component_type_size * glm::vec4::length(); j += component_type_size)
				{
					uint16_t attribute_u16 = 0; //uint16_t car un unsigned short fait 16 bits
					for(uint64_t k = 0ULL; k < component_type_size; k += sizeof(uint8_t))
					{
						attribute_u16 |= uint16_t(buffer_tg3.data.data[i + j + k] << k * 8); //8 pour convertir octets en bits
					}
					GLfloat attribute_float = GLfloat(attribute_u16) / std::numeric_limits<GLushort>::max(); //normalisation de la valeur de l'attribut
					uint64_t component = j / component_type_size;
					vec4_color[component % 4ULL] = attribute_float;
				}
				vec4_colors.push_back(vec4_color);
			}
		}
		else
		{
			logging::log("In get_vec4_color_attribute(), the requested type does not exist!", logging::Severity::WARNING);
		}
	}
	return vec4_colors;
}


}