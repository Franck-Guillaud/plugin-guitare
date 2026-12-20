# Plugin Guitare

Plugin VST3 de modélisation de mon matériel guitare (ampli Fender Blues Junior, pédales),
piloté par un pédalier Roland FC-300.

## Où en est le projet

- **Version 0.1 (test)** : une saturation simple avec trois réglages (Gain, Tonalité, Volume)
  et un interrupteur. Elle sert à valider la chaîne de fabrication.
- **Version 0.2** : pilote ASIO pour réduire la latence, son de la guitare au centre (mono).

## Récupérer le plugin

1. Onglet **Actions** du dépôt, puis la dernière compilation réussie (coche verte).
2. En bas de la page, section **Artifacts** : télécharger `Plugin-Guitare-Windows`.
3. Dans le zip :
   - `Plugin Guitare.vst3` : à copier dans `C:\Program Files\Common Files\VST3\`
   - `Plugin Guitare.exe` : version autonome, se lance sans logiciel audio.

## Technique

- Framework : [JUCE](https://juce.com) 8, C++17, CMake.
- Compilation automatique pour Windows à chaque modification (GitHub Actions).
