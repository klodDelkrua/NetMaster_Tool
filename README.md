# NetMaster Tool (Fedora Edition) 🚀

## 📌 Présentation
NetMaster Tool est une application console développée en **C++** sous **Fedora 43**. Ce projet a été conçu pour approfondir les concepts fondamentaux de la couche Transport (L4) et de la couche Réseau (L3) du modèle OSI.

Il permet de manipuler les adresses IPv4, de comprendre le subnetting binaire et de réaliser des communications réseau réelles via le protocole UDP.

## 🛠 Fonctionnalités
* **Calculateur de Sous-Réseau (VLSM/CIDR)** : Détermine l'adresse réseau, le broadcast et le nombre d'hôtes à partir d'une IP et d'un préfixe.
* **Serveur UDP** : Écoute et réceptionne des datagrammes sur un port spécifique en utilisant les sockets POSIX.
* **Client UDP** : Envoie des messages à n'importe quelle destination IP/Port.
* **Scanner de Ports TCP** : Analyse la disponibilité des services sur une machine cible.

## 🎓 Concepts Réseau Appliqués
* **Sockets POSIX** : Utilisation de `socket()`, `bind()`, `sendto()` et `recvfrom()`.
* **Logique Binaire** : Application de masques de sous-réseau via l'opérateur ET logique (`&`).
* **Gestion des Signaux** : Protection contre `SIGPIPE` pour la stabilité du flux.
* **Optimisation Réseau** : Utilisation de `SO_REUSEADDR` pour la réutilisation immédiate des ports.

## 🚀 Installation & Compilation
Assurez-vous d'avoir les outils de développement installés sur votre Fedora :
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake gcc-c++
