# Conventions
- Quand une classe B hérite d'une classe de base A et que la classe A dispose de membres qu'il faut initialiser, la classe B doit appeler le constructeur de la classe de A, ce dernier doit permettre à la classe B d'initialiser les membres en question.
```
class A
{
    public:
	A(int a, int b)
	  : a_(a), b_(b)
	{}
        int a_, b_;
};

class B : public A
{
    public:
        B() : A(42, 69)
        {}
};
```
- Dans les fichiers GLSL, écrire les ```#include``` juste après la ligne ```#version```
- Dans les fichiers GLSL, utiliser l'extension .glsl pour ceux qui contiennent que des définitions de fonctions/variables
- Dans les fichiers GLSL qui ont l'extension .glsl, ne pas écrire la ligne ```#version XXX```
- Dans les fichiers GLSL qui ont l'extension .glsl, ne pas utiliser ```#pragma once``` (n'est pas forcément supporté) mais plutôt :
```
#ifndef XXX
#define XXX
//...
#endif
```

- Lambdas :
```
auto lambda = [](const std::string& str) -> bool
{
	return true;
};
```
- Convention de nommage des id : 
	- tous les identifiants retournés par OpenGL devront être stockés dans des variables dont le nom est XXX_gl_id_
	- tous les identifiants retournés par OpenAL devront être stockés dans des variables dont le nom est XXX_al_id_
	- tous les identifiants de ressources (fichier resource_manager) devront être stockés dans des variables dont le nom est XXX_res_id_
- La model matrix doit être nommée "model_matrix" et non "transformation_matrix"
- Quand je créer une méthode qui retourne une structure de données contenant plusieurs éléments, ne pas la nommer ```get_elements()``` mais ```get_all_elements()```
- Quand je crée plusieurs types templates, utiliser le préfixe T : ```template <typename Tid, typename Tres>```
- Dans les destructeurs, en plus de libérer la mémoire des membres, leur donner en plus leur valeur initiale (ex : nullptr pour un pointeur, 0 pour un ID OpenGL etc.)
- Quand une classe à un ou plusieurs références en membre, les indiquer en premier dans la liste des membres de la classe (fichier .h)
- Quand deux champs ont le même type et sont liés entre eux, les écrire sur une même ligne :
```int initial_width_, initial_height_;```
- Quand je veux récupérer un pointeur sur un char à partir d'une string, utiliser ```.c_str()``` et non ```.data()``` (les deux méthodes sont équivalentes mais ```.c_str()``` est plus "explicite")
- Quand je récupère la longueur d'une std::string, soit utiliser toujours ```.size()``` ou ```.length()``` mais ne pas mixer les deux
- Quand je récupère un pointeur depuis une méthode, tester directement à nullptr dans le if :
```
if(ShaderProgram* shader_program = resource::get_currently_bound_shader(); shader_program != nullptr)
{
	...
}
```
- Dans un fichier .cpp, toujours inclure son fichier .h associé en premier
- Quand j'itère sur un std::map/std::unordered_map, utiliser la syntaxe suivante :
```
for (const auto& [ key, value ] : map)
{
	std::cout << key << ": " << value << std::endl;
}
```
- Quand une méthode est supprimée (= delete), ne pas donner de nom aux paramètres
- Quand une classe indique une classe friend, l'indiquer en-dehors de public, protected et private :
```
class ClassA
{
	friend class ClassB;
	...
};
```
- Si je veux afficher un glm::vec ou glm::mat, utiliser ce code :
```
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/io.hpp>
```
- Quand je crée un std::vector et que je met directement des valeurs dedans, préférer le faire dans le constructeur du vector ({a, b, c}) plutôt que d'appeler ```push_back()```
- Il ne faudrait pas utiliser std::string_view en tant que clef dans une std::map ou std::unordered_map
- Définir des variables dans des if quand c'est possible
- Ordre pour rule of 5 :
```
explicit glTFFile(std::string_view path);
glTFFile(const glTFFile& gltf_file);
glTFFile(glTFFile&& gltf_file);
glTFFile& operator=(const glTFFile& gltf_file);
glTFFile& operator=(glTFFile&& gltf_file);
~glTFFile();
```
- Utiliser "using" pour les types complexes
- Pour les getters qui peuvent échouer (ex : retourner qqc d'un tableau en indiquant un nom en argument), retourner un const ptr* est une bonne idée : si l'objet demandé n'existe pas, on retourne nullptr
- Marquer « compute » au lieu de « calculate »
- Membres des enums dans l'ordre alphabétique
- Mettre une valeur inutilisée (ex : UNUSED) dans les enum pour représenter l’absence de valeur (ex : dans l’enum Direction pour représenter l’absence de direction sur le Player)
- Placement des struct/enum dans un seul fichier au lieu de les répartir dans plusieurs classes (voir Hell/Common/Enums.h)
- Pour la struct Texture (et d’autres s’il y en a), retirer le constructeur et directement donner une valeur par défaut aux membres (voir https://github.com/isocpp/CppCoreGuidelines/blob/master/CppCoreGuidelines.md#c48-prefer-default-member-initializers-to-member-initializers-in-constructors-for-constant-initializers)
- Marquer glTF et non GLTF
- Utiliser le constructeur à un seul argument pour un glm::vec qui a la même valeur pour tous ses éléments
- Utiliser le constructeur à un seul argument pour vec (GLSL)
- Utiliser le constructeur par défaut de std::string à la place de faire ça : ```std::string str = "";```
- Rendre explicite les constructeurs à un paramètre
- Ne pas hésiter à utiliser plusieurs return dans une méthode si ça la simplifie
- Ajouter un suffixe derrière les types nécessaires (ex : LL pour long long, ULL pour unsigned long long <=> std::size_t) si c'est utile
- Ne pas avoir de membres qui soient public inutilement => avoir des getters si nécessaire d’obtenir la valeur et éviter de modifier la valeur dans d’autres classes si possible
- Namespace vs classe (quelle classe peut être transformée en namespace ??) et utiliser au maximum des free functions (voir toutes les méthodes qui n'accèdent à aucun membre)
- Pour tous les objets de types ```tg3_*```, les nommer ```*_tg3```
- Pour les float dans GLSL, ne pas mettre de suffixe "f" car le type flottant de base est "float". Pour représenter un double, mettre le suffixe lf ou LF
- Marquer ```#pragma once``` au début de chaque header
- Mettre un type pour les éléments d'une enum
- Ecrire les headers "third party" avec des <...>
- Nommage des shaders "XXX.vert" "XXX.frag"
- Convention pour les variables et les includes :
```
//Convention de nommage
/* class MaClasse,
 * enum MonEnum : montype
   {
     MA_VAR
   }
 * namespace toto
 * int ma_var
 * void ma_fonc()
 * int mon_membre_;
 * const int mon_membre_const_;
 * static const int ma_var_statique_;
 */

//Convention des includes
#include "sound.h"
#include "music.h"
//Saut d'une ligne
#include <SDL2/SDL.h>
#include <glm/vec2.hpp>
#include <string_view> //mettre en premier les includes des librairies "third_party" et mettre ensuite les includes des librairies C++
//Quand on fait un include d'un fichier .h se trouvant dans le même dossier, ne pas écrire le nom du dossier
//Ex : on est dans le dossier Render. Si je veux inclure mesh.h dans un fichier du dossier Render, ne pas écrire #include Render/mesh.h mais directement écrire #include mesh.h
```

TODOs :
- Définir des variables dans des if quand c'est possible
- Créer des variables pour ne pas répéter du code inutilement
- Eventuellement remplacer les C-casts par static_cast
- Surcharger l’opérateur ```<<``` pour les glm::vec et éventuellement glm::mat etc.
- Utiliser des constructeurs avec beaucoup de paramètres ou avoir un constructeur avec peu de paramètres et les positionner à l'aide de méthodes ? (faire attention que l'objet ne soit pas erroné si l'on n'appelle pas ces méthodes => donner des valeurs par défaut ?)
- Tester avec /W4 et voir si j’ai besoin de ```GLM_FORCE_SILENT_WARNINGS``` ou de ```GLM_FORCE_EXPLICIT_CTOR```
- Gestion des états comme dans EZVN
- Comment bien gérer les états de la machine à états d’OpenGL ? => vérifier avec glIsEnabled() si j’ai activé quelque chose avec glEnable() (pour blend, depth et stencil), utiliser glGetXX() pour obtenir des informations, TODO : voir pour stocker le VBO/VAO/EBO/shader/texture/texture unit etc. actuellement bind

## Effective C++
- Il ne faut pas utiliser de macros en C++
- On peut surcharger une méthode en changeant sa constness
- Il y a une différence entre utiliser la member initialization list et le corps du constructeur pour initialiser les membres d'une classe :
	- en utilisant la member initialization list, on initialise les membres (le constructeur souhaité du membre est appelé)
	- en utilisant le corps du constructeur, on assigne une valeur aux membres (leur constructeur par défaut est appelé automatiquement avant le corps du constructeur donc les membres sont déjà initialisés, on leur assigne donc juste une nouvelle valeur => peu efficace car appel inutile au constructeur par défaut des membres)
- Quand une méthode prend en paramètre un objet (ex : ```void fonc(Model m);```), un appel à cette méthode (ex : ```fonc(m)```) va appeler le constructeur par copie de Model.
- Il faut lister les membres dans la member initialization list dans le même ordre que celui de la classe
- Toutes les méthodes générées automatiquement par le compilateur (ex : constructeur, destructeur etc.) sont "public"
- Dans une classe de base polymorphique (héritée par d'autre classe), il faut toujours y définir un destructeur virtuel. Si on ne le fait pas, uniquement le destructeur de la classe de base sera appelé et non aussi celui des classes enfants
- Si une classe dispose d'au moins une méthode virtuelle, alors elle doit presque toujours disposer d'un destructeur virtuel. Sinon, il ne faut pas définir de destructeur virtuel
- A partir de C++11, les destructeurs sont implicitement "noexcept". On peut modifier cela : ```~MaClasse() noexcept(false) {...}```
- Il ne faut jamais appeler des méthodes virtuelles (directement ou appeler une méthode qui appelle une méthode virtuelle) dans des constructeurs ou destructeurs
- Le copy assignment devrait retourner une référence sur ```*this```
- Dans le copy constructor et le copy assignment, tous les membres de la classe doivent être copiés, pas seulement une partie
- Ne pas appeler le copy constructor dans le copy assignment et inversement. S'il y a du code en commun, créer une troisième méthode, y mettre le code en commun et l'appeler dans le copy constructor et le copy assignment
- Utiliser au maximum des paramètres const ref
- Faire attention quand une méthode retourne une référence
- Utiliser au maximum des membres "private"
- Pour les fonctions non-membres non-friend, les mettre dans le même namespace que la classe à laquelle elles se rapportent
- Déclarer les variables le plus tard possible, c'est-à-dire au plus proche de là où elles sont utilisées. De plus, éviter d'initialiser la variable après l'avoir définie (ex : std::string s; s = "toto") car il y a le coût de l'appel du constructeur par défaut (ex : std::string s("toto"))
- L'avantage de ```static_cast<T>(...)``` par rapport à ```T(...)``` est de pouvoir trouver les casts avec CTRL+F
- Idée de retourner une const ref pour un getter mais il faudrait ne pas retourner de ref, pointeur ou itérateur

TODO : chapitres 6, 7, 8 et 9 d'Effective C++ si besoin

## Effective Modern C++
- Utiliser nullptr à la place de NULL car ce dernier étant souvent représenté comme un entier (valeur 0), on a le problème suivant : ```void f(int x); void f(int* x); f(NULL);``` => ici, l'appel à f est ambiguë car NULL étant représenté comme un entier, les deux surcharges sont candidates. Dans le cas ```f(nullptr)```, nullptr n'étant pas représenté comme un entier, l'appel n'est pas ambiguë et l'appel à ```void f(int* x)``` est correctement réalisé
- TODO

