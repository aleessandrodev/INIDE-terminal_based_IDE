<div align="center">

# INIDE

![Language](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=c%2B%2B&logoColor=white)
![Version](https://img.shields.io/badge/version-v0.0.8a-blue)
![Platform](https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Linux-0078D6?logo=linux&logoColor=white)
![Status](https://img.shields.io/badge/status-in%20sviluppo-orange)
![License](https://img.shields.io/badge/license-MIT-green)

🇬🇧 [English](README.md) · 🇮🇹 Italiano

</div>
<img width="1919" height="1079" alt="image" src="https://github.com/user-attachments/assets/aaf73183-f740-4e63-af15-edbdedd55363" />

---

## 📖 Indice

- [Descrizione](#-descrizione)
- [Correzioni](#-cosa-cè-di-nuovo-nella-v008a)
- [Errori conosciuti](#%EF%B8%8F-errori-conosciuti)
- [Le due pagine](#-le-due-pagine)
- [Comandi](#-comandi)
- [Linguaggi supportati](#-linguaggi-supportati)
- [Struttura del progetto](#-struttura-del-progetto)
- [Requisiti](#-requisiti)
- [Build](#-build)
- [Roadmap](#-roadmap)
- [Contribuire](#-contribuire)
- [Licenza](#-licenza)
- [Autore](#-autore)

---

## 📝 Descrizione

**INIDE** è un IDE a riga di comando scritto in **C++**. Funziona interamente nel terminale, ha un editor ispirato a **VIM** e permette di scrivere, compilare ed eseguire codice senza uscire dal programma.

> Il progetto è in sviluppo attivo (`v0.0.8a`): alcune funzionalità possono cambiare.

---

## ✨ Cosa c'è di nuovo nella v0.0.8a

  - Risolto un errore che non permetteva l'esecuzione di un programma `.py` o `.java` su dispositivi che usano Linux.
  - Risolto errore che non permetteva la visualizzazione delle line degli errori nell'IDE dopo aver effettuato un `acr` o `cr`.
  - Aggiunta la memorizzazione dei messaggi in input e output inviati in console per permettere la visualizzazione dei precedenti comandi inviati e output ricevuti nella pagina **funzioni**

---

## ⚠️ Errori conosciuti

  - Se si scrive sull'ultima riga di un file e se la lunghezza del file che si sta modificando è pari a **9**, **999**, **9999**...ecc, il cursore apparirà in una posizione errata rispetto a quella reale. Il cursore appare un carattere prima di dove dovrebbe essere, ne consegue che si vedrà l'apparizione dei caratteri non dove aspettato. Per risolvere allungare premendo `enter` di una riga il file.

> **TUTTI GLI ERRORI CONOSCIUTI VERRANNO RISOLTI NELLE VERSIONI SUCCESSIVE**

---

## 📑 Le due pagine

INIDE è organizzato in due pagine:

| Pagina | Descrizione |
| ------ | ----------- |
| **Funzioni** | Elenco ed esecuzione dei comandi (salvataggio, compilazione, creazione file, ecc.) con console integrata: crea cartelle, spostati, crea o elimina file con i comandi di sistema  |
| **Editor** | Modifica del file aperto |


---

## ⌨️ Comandi

I comandi si digitano dalla pagina **Funzioni**.

| Comando | Azione |
| ------- | ------ |
| `q`   | Esci dal programma |
| `s`   | Salva il file |
| `b`   | Torna indietro |
| `c`   | Compila (solo C++) |
| `r`   | Esegui il file |
| `cr`  | Compila ed esegui (solo C++) |
| `ac`  | Compilazione automatica (solo C++) |
| `acr` | Compilazione automatica ed esecuzione (solo C++) |
| `sfe` | Cerca un file dall'estensione |
| `sfn` | Cerca un file dal nome |
| `el`  | Livello di errore |
| `cf`  | Crea un file |
| `of`  | Apri un file |


> 💡 `c` e `cr` funzionano solo per **C++**. `r` funziona per tutti i linguaggi che si possono aprire con un doppio click (es. `py`, `html`).

---

## 🌐 Linguaggi supportati

Estensioni riconosciute dall'editor:

| Estensione | Linguaggio |
| ---------- | ---------- |
| `.cpp`          | C++ |
| `.py`           | Python |
| `.java`         | Java |
| `.js`           | JavaScript |
| `.html`, `.htm` | HTML |
| `.css`          | CSS |
| `.json`         | JSON |

---

## 🗂️ Struttura del progetto

```
INIDE/
├── main.cpp          # Punto di ingresso
├── global.h/.cpp     # Variabili e impostazioni globali
├── codeLine.h/.cpp   # Gestione delle righe di codice
├── cursor.h/.cpp     # Gestione del cursore
├── console.h/.cpp    # Input/output su terminale
├── read.h/.cpp       # Lettura dei file
├── write.h/.cpp      # Scrittura dei file
├── language.h/.cpp   # Riconoscimento dei linguaggi
├── runner.h/.cpp     # Compilazione ed esecuzione
├── fileIO.h/.cpp     # Input/Output dei file
├── platform.h/.cpp     # Layer di compatibilità terminale
├── conioCrossPlatform.h/.cpp     # _getch portabile Windows/Linux
└── SyntaxHighlighting.h
```

---

## 📋 Requisiti

- **Windows** or **Linux**
- **g++ (MinGW)** per compilare i sorgenti
- Per usare `:c` / `:cr` serve un compilatore C++ raggiungibile dal terminale

---

## 🚀 Build

```bash
git clone -b v0.0.8a https://github.com/aleessandrodev/INIDE-terminal_based_IDE.git
cd INIDE-terminal_based_IDE
g++ *.cpp -o inide.exe
```


---

## 🛣️ Roadmap

- [x] Editor ispirato a VIM
- [x] Compilazione ed esecuzione da editor
- [x] Console integrata
- [x] Syntax highlighting
- [ ] Undo / Redo
- [x] Copia / Incolla
- [ ] Cursore multiplo
- [x] Supporto Linux e macOS

---

## 🤝 Contribuire

1. Fai un **fork** del progetto
2. Crea un branch (`git checkout -b feature/nome-feature`)
3. Fai commit (`git commit -m "Aggiunge nome-feature"`)
4. Fai push (`git push origin feature/nome-feature`)
5. Apri una **Pull Request**

Per bug o suggerimenti apri una [issue](https://github.com/aleessandrodev/INIDE/issues).

---

## 📄 Licenza

Distribuito sotto licenza **MIT**. Vedi il file `LICENSE`.

---

## 👤 Autore

**Alessandro** — [@aleessandrodev](https://github.com/aleessandrodev)

---

<div align="center">

Se il progetto ti piace, lascia una ⭐

</div>
