#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>//Pour la détection de répétitions
#include <cstdio>//Pour sprintf
#include <cmath>//Pour les calculs de caméra
#ifdef _WIN32 // Pour la gestion de la console sous Windows
#include <windows.h>//Pour AllocConsole et Sleep
#include <conio.h>//Pour _kbhit et _getch qui servent à détecter les entrées clavier sans bloquer
#endif// _WIN32
#include <SFML/Graphics.hpp>//Pour l'interface graphique
#include "../include/Jeu.hpp"
 
// Point d'entrée principal du programme
int main(int argc, char** argv) {
    std::string fichier = "grille.txt", mode = "gui";//Par défaut mode GUI
    int generations = 0, delayMs = 100, saveMode = 0;
    bool showConsole = false, hasSaveFlag = false;//Indique si l'utilisateur a spécifié un mode de sauvegarde via les arguments
 
    if (argc > 1) fichier = argv[1];// Premier argument : fichier de grille
    if (argc > 2) mode = argv[2];// Deuxième argument : mode d'affichage
    if (argc > 3) {// Troisième argument : nombre de générations
        try { generations = std::stoi(argv[3]); } catch(...) { }// Ignore les erreurs de conversion et garde la valeur par défaut
    } else {
        auto getInput = [](const std::string& prompt) {
            std::cout << prompt << std::flush;
            std::string result;
            std::getline(std::cin, result);
            return result;
        };
       
        std::string input = getInput("Fichier de grille : ");
        if (!input.empty()) fichier = input;// S'il y a une entrée, on la prend
       
        input = getInput("Mode ('gui' ou 'console') : ");
        if (!input.empty()) mode = input;
       
        input = getInput("Nombre de generations (0 = infini) : ");
        if (!input.empty()) try { generations = std::stoi(input); } catch(...) { }//
       
        input = getInput("Vitesse entre chaque generation en ms (defaut 100) : ");
        if (!input.empty()) try { delayMs = std::stoi(input); } catch(...) { }
    }
 
    for (int i = 1; i < argc; ++i) {// Analyse des arguments supplémentaires
        std::string a = argv[i];
        if (a == "--save-all") { saveMode = 1; hasSaveFlag = true; }
        else if (a == "--no-save") { saveMode = 2; hasSaveFlag = true; }
        else if (a == "--save-final") { saveMode = 0; hasSaveFlag = true; }
        else if (a == "--show") { showConsole = true; }
        else if (a.rfind("--delay=", 0) == 0) {
            try { delayMs = std::stoi(a.substr(8)); } catch(...) { }
        }
    }
 
    if (!hasSaveFlag) {// Demande le mode de sauvegarde si non spécifié
        std::string saveInput;
        std::cout << "Mode de sauvegarde - Generation final si vous tapez rien, Tapez a pour sauvegarder toutes les generations : " << std::flush;
        if (std::getline(std::cin, saveInput) && !saveInput.empty()) {
            if (saveInput[0] == 'a' || saveInput[0] == 'A') saveMode = 1;
            else if (saveInput[0] == 'n' || saveInput[0] == 'N') saveMode = 2;
            else if(saveInput[0] == 'f' || saveInput[0] == 'F') saveMode = 0;
        }
    }
 
    try {
        Jeu jeu(fichier);// Initialisation du jeu avec la grille donnée
        jeu.getGrille().setTorique(true);// Active le mode torique par défaut
        jeu.getRegle()->setVitesse(delayMs);// Définit la vitesse d'évolution
 
        auto captureCurrent = [&]() {// Capture l'état actuel de la grille
            std::vector<std::string> snap;
            int l = jeu.getGrille().getLignes(), c = jeu.getGrille().getColonnes();
            snap.reserve(l);
            for (int i = 0; i < l; ++i) {
                std::string row(c, ' ');
                for (int j = 0; j < c; ++j) row[j] = jeu.getGrille().getCellule(i, j);
                snap.push_back(row);
            }
            return snap;//Retourne le snapshot qui est une grille de caractères pour représenter l'état actuel de la grille
        };
 
        auto snapshotKey = [](const std::vector<std::string>& snap) {// Génère une clé unique pour un snapshot de grille afin de détecter les répétitions
            std::string k;
            for (const auto& r : snap) {
                k.append(r);
                k.push_back('\n');
            }
            return k;//k est la clé unique représentant l'état de la grille
        };
 
        auto restaurerSnapshot = [&](const std::vector<std::string>& snap) {// Restaure un snapshot dans la grille du jeu
            if (snap.empty()) return;
            int l = snap.size(), c = snap[0].size();
            for (int i = 0; i < l; ++i)
                for (int j = 0; j < c; ++j) {
                    char s = snap[i][j];
                    jeu.getGrille().setCellule(i, j, s == '1' || s == 'O', s);//Restaure chaque cellule selon le snapshot
                }
        };
 
        std::vector<std::string> initial = captureCurrent();// Capture l'état initial de la grille
        bool useRepeatDetection = (generations > 0);// Active la détection de répétitions si un nombre fini de générations est spécifié
        std::unordered_set<std::string> seenSnapshots;// Ensemble pour stocker les snapshots déjà vus
        if (useRepeatDetection) seenSnapshots.insert(snapshotKey(initial));// Ajoute l'état initial aux snapshots vus
 
        if (mode == "console") {//Si le mode console est choisi
#ifdef _WIN32
            if (GetConsoleWindow() == NULL) {
                AllocConsole();// Alloue une console si elle n'existe pas déjà
                freopen("CONOUT$", "w", stdout);// Redirige les flux d'entrée/sortie vers la console
                freopen("CONIN$", "r", stdin);// Redirige les flux d'entrée/sortie vers la console
                std::ios::sync_with_stdio();// Synchronise les flux C et C++ pour une utilisation cohérente
            }
#endif
            int gen = 0, rows = jeu.getGrille().getLignes(), cols = jeu.getGrille().getColonnes();// Nombre de générations effectuées et dimensions de la grille
            while (true) {
                if (showConsole) {
                    std::cout << "--- Generation " << gen << " ---\n";// Affiche le numéro de génération
                    for (int i = 0; i < rows; ++i) {
                        for (int j = 0; j < cols; ++j)
                            std::cout << ((jeu.getGrille().getCellule(i, j) == '1' || jeu.getGrille().getCellule(i, j) == 'O') ? '1' : '0') << ' ';// Affiche chaque cellule de la grille
                        std::cout << '\n';
                    }
                }
 
                ++gen;
                jeu.evoluer(true);
 
                if (useRepeatDetection) {
                    std::string key = snapshotKey(captureCurrent());// Génère la clé du snapshot actuel pour la détection de répétitions et vérifie si elle a déjà été vue
                    if (seenSnapshots.find(key) != seenSnapshots.end()) {// Si la clé existe déjà, une répétition est détectée
                        std::cout << "Grille repetee detectee : arret a la generation " << gen << "\n";
                        break;
                    }
                    seenSnapshots.insert(key);// Ajoute la clé actuelle aux snapshots vus
                }
 
                if (saveMode == 1) {// Sauvegarde chaque génération si le mode de sauvegarde est activé
                    char buf[64];
                    sprintf(buf, "grille_gen_%04d.txt", gen);
                    jeu.getGrille().sauvegarder(std::string(buf));
                }
 
                if (generations > 0 && gen >= generations) break;
 
#ifdef _WIN32
                if (_kbhit()) {// Vérifie si une touche a été pressée et la traite
                    int ch = _getch();// Lit le caractère pressé
                    if (ch == 'r' || ch == 'R') {// Réinitialise la grille à l'état initial
                        restaurerSnapshot(initial);// Restaure l'état initial
                        gen = 0;// Réinitialise le compteur de générations
                    } else if (ch == 'q' || ch == 'Q') return 0;
                }
                Sleep(delayMs);// Pause pendant le délai spécifié
#endif
            }
           
            if (saveMode == 0) jeu.getGrille().sauvegarder("grille_final.txt");
        } else {
            int rows = jeu.getGrille().getLignes(), cols = jeu.getGrille().getColonnes();
            sf::RenderWindow window(sf::VideoMode(cols * 10, rows * 10), "Conway - Jeu de la Vie");
            window.setVerticalSyncEnabled(true);// Active la synchronisation verticale afin de limiter le framerate
            window.requestFocus();// Assure que la fenêtre a le focus pour recevoir les entrées clavier
 
            bool paused = false, guiUseRepeatDetection = false;
            int gui_gen = 0, selectedRow = -1, selectedCol = -1, structureRotation = 0, lastPlacedStructure = -1, historyIndex = 0;
            float cameraX = 0.0f, cameraY = 0.0f;
            bool mouseDown = false;
//initialisation des variables pour l'interface graphique
            int lastToggledRow = -1, lastToggledCol = -1;
            std::vector<std::vector<std::string>> history = {initial};
            std::unordered_set<std::string> guiSeenSnapshots = {snapshotKey(initial)};
 
            auto placeStructure = [&](int id, const std::vector<std::vector<int>>* pattern) {// Place une structure à la position sélectionnée
                if (paused && selectedRow != -1 && selectedCol != -1) {
                    lastPlacedStructure = id;// Mémorise la dernière structure placée
                    structureRotation = 0;
                    jeu.getGrille().placerStructure(selectedRow, selectedCol, *pattern);// Place la structure sur la grille
                    auto snap = captureCurrent();
                    history.push_back(snap);
                    historyIndex = (int)history.size() - 1;
                }
            };
 
            while (window.isOpen()) {//Tant que la fenêtre est ouverte
                sf::Event event;
                unsigned int winWidth = window.getSize().x, winHeight = window.getSize().y;// Récupère la taille actuelle de la fenêtre
                int currentCellSize = std::min((int)winWidth / cols, (int)winHeight / rows);
                if (currentCellSize < 1) currentCellSize = 1;
                // renderCellSize doit être visible dans tout le scope de la boucle
                int renderCellSize = currentCellSize;
                // calculer offsets pour centrer la grille (bandes noires si nécessaire)
                int scaledWidth = cols * renderCellSize;
                int scaledHeight = rows * renderCellSize;
                int offsetX = ((int)winWidth - scaledWidth) / 2;
                int offsetY = ((int)winHeight - scaledHeight) / 2;
                if (offsetX < 0) offsetX = 0;
                if (offsetY < 0) offsetY = 0;
                sf::RectangleShape rect(sf::Vector2f((float)renderCellSize, (float)renderCellSize));
               
                while (window.pollEvent(event)) {
                    if (event.type == sf::Event::Closed) {
                        window.close();
                    } else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                        //Verifie si une cellule a été cliquée et la bascule en vivante/morte
                        mouseDown = true;
                        lastToggledRow = -1; lastToggledCol = -1;
                        {
                            int mx = event.mouseButton.x;
                            int my = event.mouseButton.y;
                            int renderCellSize = currentCellSize;
                            if (renderCellSize < 1) renderCellSize = 1;
                            int gridCol = (int)std::floor(cameraX + (float)mx / renderCellSize);
                            int gridRow = (int)std::floor(cameraY + (float)my / renderCellSize);
                            if (gridCol >= 0 && gridCol < cols && gridRow >= 0 && gridRow < rows) {
                                selectedCol = gridCol;
                                selectedRow = gridRow;
                                char cur = jeu.getGrille().getCellule(gridRow, gridCol);
                                if (cur == '1' || cur == 'O') jeu.getGrille().setCellule(gridRow, gridCol, false, '0');// Bascule la cellule cliquée en morte si elle est vivante
                                else jeu.getGrille().setCellule(gridRow, gridCol, true, '1');
                                lastToggledRow = gridRow; lastToggledCol = gridCol;
                                if (paused) {
                                    if (historyIndex >= 0 && historyIndex < (int)history.size())
                                        history[historyIndex] = captureCurrent();
                                }
                            }
                        }
                    } else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {// Relâchement du clic de souris gauche et arrêt du dessin
                        mouseDown = false;
                        lastToggledRow = -1; lastToggledCol = -1;
                    } else if (event.type == sf::Event::MouseMoved) {
                        if (mouseDown) {
                            int mx = event.mouseMove.x;
                            int my = event.mouseMove.y;
                            int renderCellSize = currentCellSize;
                            if (renderCellSize < 1) renderCellSize = 1;
                            int gridCol = (int)std::floor(cameraX + (float)mx / renderCellSize);
                            int gridRow = (int)std::floor(cameraY + (float)my / renderCellSize);
                            if (gridCol >= 0 && gridCol < cols && gridRow >= 0 && gridRow < rows) {
                                if (gridRow != lastToggledRow || gridCol != lastToggledCol) {
                                    char cur = jeu.getGrille().getCellule(gridRow, gridCol);
                                    if (cur == '1' || cur == 'O') jeu.getGrille().setCellule(gridRow, gridCol, false, '0');
                                    else jeu.getGrille().setCellule(gridRow, gridCol, true, '1');
                                    lastToggledRow = gridRow; lastToggledCol = gridCol;
                                    if (paused) {
                                        if (historyIndex >= 0 && historyIndex < (int)history.size())
                                            history[historyIndex] = captureCurrent();
                                    }
                                }
                            }
                        }
                    } else if (event.type == sf::Event::KeyPressed) {//si une touche est pressée alors on la traite
                        auto advanceHistory = [&]() {
                            if (historyIndex + 1 < (int)history.size()) {
                                ++historyIndex;
                                restaurerSnapshot(history[historyIndex]);
                                gui_gen = historyIndex;
                            } else {
                                jeu.evoluer(true);
                                ++gui_gen;
                                auto newSnap = captureCurrent();
                                history.push_back(newSnap);
                                ++historyIndex;
                                if (guiUseRepeatDetection && guiSeenSnapshots.find(snapshotKey(newSnap)) != guiSeenSnapshots.end()) {// Détection de répétition
                                    sf::sleep(sf::milliseconds(200));
                                    window.close();
                                }
                                guiSeenSnapshots.insert(snapshotKey(newSnap));
                            }
                        };
                       
                        if (event.key.code == sf::Keyboard::Space) paused = !paused;// Bascule le mode pause si la barre espace est pressée
                        else if (event.key.code == sf::Keyboard::R) {
                            if (paused && lastPlacedStructure != -1 && selectedRow != -1 && selectedCol != -1 && lastPlacedStructure < 2) {// Rotation de la dernière structure placée
                                structureRotation = (structureRotation + 1) % 4;
                                const std::vector<std::vector<int>>* pattern = nullptr;
                                if (lastPlacedStructure == 0) {
                                    const std::vector<std::vector<int>>* patterns[] = {&Structures::GLIDER, &Structures::GLIDER_90, &Structures::GLIDER_180, &Structures::GLIDER_270};// Modèles de planeur dans différentes rotations qu'on récupère depuis Cellule.hpp grâce à la structure Structures et par référence
                                    pattern = patterns[structureRotation];
                                } else if (lastPlacedStructure == 1) {
                                    const std::vector<std::vector<int>>* patterns[] = {&Structures::BLINKER, &Structures::BLINKER_90, &Structures::BLINKER, &Structures::BLINKER_90};
                                    pattern = patterns[structureRotation];
                                }
                                if (pattern) {
                                    restaurerSnapshot(history[historyIndex]);
                                    jeu.getGrille().placerStructure(selectedRow, selectedCol, *pattern);
                                    history[historyIndex] = captureCurrent();
                                }
                            } else {
                                restaurerSnapshot(initial);
                                gui_gen = 0;
                                history.clear();
                                history.push_back(initial);
                                historyIndex = 0;
                                structureRotation = 0;
                                lastPlacedStructure = -1;
                            }
                        } else if (event.key.code == sf::Keyboard::Q) window.close();// Ferme la fenêtre si Q est pressé
                        else if (event.key.code == sf::Keyboard::Left) {
                            if (!paused) {
                                cameraX -= 3.0f;
                                if (cameraX < 0.0f) cameraX = 0.0f;
                            } else if (historyIndex > 0) {
                                --historyIndex;
                                restaurerSnapshot(history[historyIndex]);
                                gui_gen = historyIndex;
                            }
                        } else if (event.key.code == sf::Keyboard::Right) {// Avance dans l'historique ou déplace la caméra
                            if (!paused) {
                                cameraX += 3.0f;
                                if (cameraX + (float)winWidth / currentCellSize > cols)
                                    cameraX = cols - (float)winWidth / currentCellSize;
                            } else advanceHistory();
                        } else if (event.key.code == sf::Keyboard::Up) {
                            cameraY -= 3.0f;
                            if (cameraY < 0.0f) cameraY = 0.0f;
                        } else if (event.key.code == sf::Keyboard::Down) {
                            cameraY += 3.0f;
                            if (cameraY + (float)winHeight / currentCellSize > rows)
                                cameraY = rows - (float)winHeight / currentCellSize;
                        } else if (event.key.code == sf::Keyboard::G) placeStructure(0, &Structures::GLIDER);// Place un planeur si G est pressé
                        else if (event.key.code == sf::Keyboard::B) placeStructure(1, &Structures::BLINKER);// Place un clignoteur si B est pressé
                        else if (event.key.code == sf::Keyboard::L) placeStructure(2, &Structures::GLIDER_GUN);// Place un canon à planeur si L est pressé
                        else if (event.key.code == sf::Keyboard::U) placeStructure(3, &Structures::GLIDER_FACTORY);// Place une usine à planeur si U est pressé
                        else if (event.key.code == sf::Keyboard::T) guiUseRepeatDetection = !guiUseRepeatDetection; // T: toggle detection de repetition
                    }
                }
 
                window.clear(sf::Color::Black);// Efface la fenêtre avec une couleur noire
                for (int i = 0; i < rows; ++i) {
                    for (int j = 0; j < cols; ++j) {
                        int screenRow = (int)(i - cameraY), screenCol = (int)(j - cameraX);
                        if (screenRow * renderCellSize >= (int)winHeight || screenCol * renderCellSize >= (int)winWidth) continue;
                        if ((screenRow + 1) * renderCellSize < 0 || (screenCol + 1) * renderCellSize < 0) continue;
                       
                        char s = jeu.getGrille().getCellule(i, j);
                        rect.setSize(sf::Vector2f((float)renderCellSize, (float)renderCellSize));
                        rect.setPosition((float)(screenCol * renderCellSize), (float)(screenRow * renderCellSize));
                        if (s == 'O') rect.setFillColor(sf::Color(0,200,0));
                        else if (s == 'X') rect.setFillColor(sf::Color(200,0,0));// Cellule récemment née ou morte
                        else rect.setFillColor((s == '1' || s == 'O') ? sf::Color::White : sf::Color::Black);// Cellule vivante ou morte
                        rect.setOutlineThickness(0.5f);// Définit l'épaisseur du contour des cellules
                        rect.setOutlineColor(sf::Color(80,80,80));// Définit la couleur du contour des cellules
                        window.draw(rect);
                    }
                }
               
                if (paused && selectedRow != -1 && selectedCol != -1) {// Dessine un rectangle de sélection autour de la cellule sélectionnée en mode pause
                    int screenRow = (int)(selectedRow - cameraY), screenCol = (int)(selectedCol - cameraX);// Calcule la position à l'écran de la cellule sélectionnée
                    sf::RectangleShape selection(sf::Vector2f((float)renderCellSize, (float)renderCellSize));// Crée un rectangle de la taille d'une cellule
                    selection.setPosition((float)(screenCol * renderCellSize), (float)(screenRow * renderCellSize));// Positionne le rectangle sur la cellule sélectionnée
                    selection.setFillColor(sf::Color(255, 255, 0, 50));// Remplit le rectangle avec une couleur jaune transparente
                    selection.setOutlineThickness(2.0f);// Définit l'épaisseur du contour du rectangle
                    selection.setOutlineColor(sf::Color::Yellow);// Définit la couleur du contour du rectangle
                    window.draw(selection);
                }
 
                window.display();
 
                if (!paused) {
                    jeu.evoluer(true);
                    ++gui_gen;
                    auto snap = captureCurrent();
                    history.push_back(snap);
                    historyIndex = (int)history.size() - 1;
                    if (guiUseRepeatDetection && guiSeenSnapshots.find(snapshotKey(snap)) != guiSeenSnapshots.end()) {
                        window.close();
                    }
                    guiSeenSnapshots.insert(snapshotKey(snap));
                    sf::sleep(sf::milliseconds(delayMs));
                } else {
                    sf::sleep(sf::milliseconds(50));
                }
 
                if (generations > 0 && gui_gen >= generations) {
                    sf::sleep(sf::seconds(1));
                    window.close();
                }
            }
        }
 
    } catch (const std::exception& e) {
        std::cerr << "Erreur lors de l'execution : " << e.what() << std::endl;
        return 1;
    }
 
    return 0; 
}
