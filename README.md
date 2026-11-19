# DURUM LABS — by Room Labs

Plugin instrument (VST3 / AU / application autonome) en forme de durum. Le durum est fermé en vue « showroom » et se déroule pour révéler trois sections :

| Section | Ce que ça fait |
|---|---|
| **Sauce** | 2 slots. Chaque sauce ajoute une couche d'instrument : Mayonnaise = Pad, Ketchup = Basse (octave −1), Brésilienne = Pluck (octave +1), Samouraï = Synthé lead. Une « dose » par slot. |
| **Viande** | Moteur granulaire. Kefta = grains courts croustillants, Adana = grains épicés (désaccord), Pita = grains longs moelleux, Végan = son clean. La grille XY déforme le dessin et le son (gauche/droite = position, haut/bas = taille). Cuisson = mélange, Épices = variation de hauteur. |
| **Fluidité** | Reverb, chorus, flanger en forme de gouttes. |

Barre basse : preset, volume master, MIDI Learn, choix du skin. 4 skins : Or épicé, Gourmet crème, Poivre & sésame, Nuit électronique.

## Instruments (v0.1 — synthèse, sans samples)
Pianos (Cartoon, Casio enfant, classique) · Orientaux (Oud, Ney, Qanun) · Flûte de pan · Pads (Analog, Tribal) · Arpégiateur (suit le tempo de l'hôte) · Riser · Synthés (Moog Grill, Synthé Proute) · Pluck & Lead · Basses (Sub, réelle) · Guitares (sèche, électrique) · Cloches, Marimba, Kalimba · Percussions (Darbouka, Tabla, Djembé — 3 frappes différentes selon la note).

25 presets d'usine.

## Viewer web
Aperçu jouable : https://claude.ai/artifact/DUSjHhEKerd6e1aKGzBWLE

`viewer/index.html` : la même interface, jouable dans le navigateur (Web Audio). Publiée sur GitHub Pages par la compilation (si le dépôt est public).

## Installer
Page **Actions** du dépôt → dernière compilation verte → artefacts `DurumLabs-Windows` (zip VST3 + .exe) et `DurumLabs-macOS` (DMG). Les versions taguées (`v0.2.0`…) sont aussi dans **Releases**.

## Compiler
La compilation se fait dans le cloud (GitHub Actions) à chaque push : Windows (zip VST3 + .exe), macOS (DMG universel AU + VST3 + app). Pour publier une version : créer un tag `v0.1.0`.

En local :
```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
Tests hors-ligne (joue les 25 presets, vérifie le son, exporte des captures du GUI) :
```
cmake -B build -DDURUM_TESTS=ON && cmake --build build --target DurumTests
./build/DurumTests_artefacts/Release/DurumTests captures
```

## Architecture
```
Source/
  PluginProcessor   moteur : Synthesiser 12 voix (instrument + 2 couches sauce), arpégiateur,
                    granulaire (Viande), chorus/flanger/reverb (Fluidité), MIDI Learn, état
  Params.h          identifiants de paramètres FIGÉS (ne pas renommer)
  Presets.h         presets d'usine
  dsp/Instruments   recettes de synthèse + générateur de couche (oscillateurs, corde pincée, partiels, percussions)
  dsp/Fx.h          granulaire + flanger
  gui/Skins.h       skins, textures de galette, LookAndFeel (gouttes, menus, sliders)
  gui/DurumShell    dessin de la scène : garniture, galette, rabats, aluminium, fumée
  gui/Panels        onglets, bols de sauce, viandes, grille granulaire, gouttes, barre basse
  PluginEditor      panneau central (showroom fermé / ouvert), animation de déroulé, respiration, réaction aux notes
```
Identifiants : fabricant `Rmlb`, plugin `DrLb` (AU `aumu DrLb Rmlb`).
