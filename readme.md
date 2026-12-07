# MiniGL

Scène : le sac à dos posé au-dessus d'un plan.

## Build et lancement (Windows, Visual Studio 2026)

Prérequis : Visual Studio 2026 avec le workload C++ (CMake inclus). GLFW est fourni dans `lib/`, GLM est téléchargé par CMake (connexion internet nécessaire au premier configure).

### Avec Visual Studio
1. *Fichier > Ouvrir > Dossier* sur la racine du projet, attendre la fin du configure CMake.
2. Choisir la cible `MiniGL.exe` et lancer.
3. Le répertoire de travail doit être `bin/` (les shaders et modèles sont chargés en relatif : `shaders/...`, `resources/...`).

### En ligne de commande (Developer PowerShell)
```powershell
cmake -S . -B build -G "Visual Studio 18 2026"
cmake --build build --config Debug
cd bin
.\Debug\MiniGL.exe
```

## Contrôles
- ZQSD : déplacer la caméra
- ALT maintenu + souris : orienter la caméra
