#pragma once

#include "ui_widget.h"
#include "2D/image.h"
#include "2D/text.h"

class Button : public UIWidget
{
	public:
		struct Info
		{
			std::string text_;
			std::string image_path_; //TODO : mettre un chemin par défaut
		};

		Button(Info info, Transform2D transform, std::function<void(UIWidget* widget)> callback_function = nullptr); //TODO : créer une struct pour les deux derniers arguments ou leur donner une valeur par défaut

		const Image& get_button_image() const;
		const Text& get_button_text() const;

	private:
		Info info_;
		Image image_; //TODO : changer la couleur de l'image pour indiquer le changement d'état
		Text text_;
};