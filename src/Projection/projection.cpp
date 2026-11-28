#include "projection.h"
#include "Common/utils.h"
#include "Common/constants.h"

#include <glm/gtc/matrix_transform.hpp>

namespace projection
{

glm::mat4 get_perspective_matrix()
{
	return glm::perspectiveRH(glm::radians(45.0f), float(utils::get_viewport_width()) / float(utils::get_viewport_height()), 0.1f, 100.0f); //TODO : hardcodé
}

glm::mat4 get_orthographic_matrix()
{
	//utilisation de la taille de la fenêtre initiale (valeur fixe) pour que les éléments qui utilisent cette matrice soit redimensionnés quand la fenêtre/viewport sont redimensionnés
	return glm::orthoRH(0.0f, float(constants::initial_window_width_), float(constants::initial_window_height_), 0.0f, -1.0f, 1.0f); //l'origine (0, 0) est en haut à gauche => pas besoin d'appeler stbi_set_flip_vertically_on_load(true);
}

}