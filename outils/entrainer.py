"""Apprentissage d'un modèle Neural Amp Modeler (NAM) à partir d'une capture.

Usage : python outils/entrainer.py captures/<nom> [nb_passes]

Le dossier de capture doit contenir :
  - input.wav  : le fichier de test officiel NAM (v3), joué vers l'ampli
  - output.wav : l'enregistrement de ce qui sort de l'ampli
Le modèle (.nam) et un graphique de comparaison sont écrits dans <dossier>/modele/.
"""

import os
import sys
from pathlib import Path

# NAM importe tkinter pour son interface graphique, inutile ici.
sys.path.insert(0, str(Path(__file__).parent / "stubs"))
os.environ.setdefault("MPLBACKEND", "Agg")

import torch  # noqa: E402
from nam.train import core  # noqa: E402

dossier = Path(sys.argv[1])
passes = int(sys.argv[2]) if len(sys.argv) > 2 else 100
sortie = dossier / "modele"
sortie.mkdir(parents=True, exist_ok=True)

torch.set_num_threads(os.cpu_count() or 2)
print(f"Capture : {dossier} - {passes} passes - {os.cpu_count()} processeurs")

resultat = core.train(
    str(dossier / "input.wav"),
    str(dossier / "output.wav"),
    str(sortie),
    epochs=passes,
    ignore_checks=True,  # bruit de fond connu sur cette capture
    silent=True,
    save_plot=True,
    modelname=dossier.name,
)

if resultat is None or resultat.model is None:
    sys.exit("Échec de l'apprentissage")

esr = resultat.metadata.validation_esr
print(f"ESR de validation : {esr}")
resultat.model.net.export(str(sortie), basename=dossier.name)
print("Fichiers produits :", [p.name for p in sortie.iterdir()])
