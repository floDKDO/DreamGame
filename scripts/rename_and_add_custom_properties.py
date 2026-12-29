import bpy
import string
import os
from pathlib import Path

version = 2 # Choisir le version souhaitée (1 ou 2)
file_name = "file.gltf" # Indiquer le nom du fichier qui contient le modèle glTF
material_export = "EXPORT" # Choisir "NONE" si l'on souhaite qu'aucun material ne soit exporté

file_name_wo_ext_cap = string.capwords(Path(file_name).stem)

if version == 1: # Version 1 (importation du fichier glTF, modifications et écriture des modifications dans ce fichier glTF lors de son exportation)
    #Vider la collection avant l'importation
    for object in bpy.context.collection.objects:
        bpy.data.objects.remove(object)

    real_file_name = os.path.join("C:/", "Users/Florian/Desktop", file_name)
    bpy.ops.import_scene.gltf(filepath=real_file_name)

    # Renommage et ajout de la custom property
    gltf_node = bpy.context.collection.objects[0]
    gltf_node.name = file_name_wo_ext_cap #On assigne le bon nom au root node
elif version == 2: # Version 2 (aucune importation ou exportation, les modification sont effectuées sur le noeud Blender sélectionné)
    gltf_node = bpy.context.object
    gltf_node.name = file_name_wo_ext_cap #On assigne le bon nom au root node


# Code en commun entre les deux versions
if "modelName" not in gltf_node or gltf_node["modelName"] != file_name:
    gltf_node["modelName"] = file_name   
if gltf_node.data != None : #si le noeud possède un mesh
    gltf_node.data.name = gltf_node.name
else:
    children_recursive = gltf_node.children_recursive
    counter = 0
    for child in children_recursive:
        child.name = gltf_node.name + "." + str(counter)
        if child.data != None:
            child.data.name = child.name
        counter += 1
    
    
if version == 1:    
    bpy.ops.export_scene.gltf(filepath=real_file_name, export_yup=True, export_extras=True, export_format="GLTF_SEPARATE", export_texture_dir="textures/", export_materials=material_export)
