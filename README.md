# ReGit

Een lichte en eenvoudige Windows desktop-applicatie geschreven in C++ waarmee je de meest gebruikte Git-commando's uitvoert zonder de terminal te openen.

## Functies

* **Clone Repository:** Plak een GitHub-link en download het project met één klik.
* **Snelle Git-acties:** Directe knoppen voor `git status`, `git pull` en `git add .`.
* **Commit & Push:** Typ je commit-bericht in het tekstvak en upload je wijzigingen direct naar GitHub.
* **Live Output:** Bekijk de terugkoppeling van Git overzichtelijk in het ingebouwde output-venster.

## Vereisten

* **Besturingssysteem:** Windows 10 of 11
* **Git:** [Git voor Windows](https://git-scm.com) moet geïnstalleerd zijn op je pc.

## Gebruik

1. Download `ReGit.exe` (of bouw het bestand zelf vanuit de broncode).
2. Plaats `ReGit.exe` in de projectmap waarin je wilt werken (of start het programma om een nieuwe repository te clonen).
3. Plak een URL of gebruik de knoppen om je Git-acties uit te voeren.

## Zelf compileren (vanuit broncode)

Heb je een C++-compiler zoals MinGW (`g++`) geïnstalleerd? Dan kun je de `.exe` zelf bouwen met het volgende commando:

```bash
g++ main.cpp -o ReGit.exe -mwindows
```

*(De `-mwindows` vlag zorgt ervoor dat de app opent als een echt Windows-venster zonder zwart terminalvenster op de achtergrond.)*

## Licentie

Dit project is open-source en vrij te gebruiken.
