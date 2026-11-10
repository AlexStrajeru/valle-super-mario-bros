# Vall-E – Super Mario Bros

Proiect pentru disciplina **Inginerie Software** (anul 3), echipa nr. 5 – **Vall-E**.

| Membru | Grupa |
|---|---|
| Popa Alexandru-Nicolae | 10LF242 |
| Rusu Luca-Andrei | 10LF243 |
| Vasile Rares-Theodor | 10LF243 |
| Tudor Claudiu Andrei | 10LF243 |

Joc Super Mario Bros scris în **C++20**, cu interfața grafică în **SFML 3** și teste în **GoogleTest + GoogleMock**. Cerințele sunt în [`Cerinte/`](Cerinte/), iar planul în [`docs/PLAN.md`](docs/PLAN.md).

---

## Pornire rapidă

### Ce trebuie instalat (o singură dată)

- **Visual Studio 2022 (17.6+) sau Visual Studio 2026**, cu workload-ul **Desktop development with C++**.
  - Componenta **vcpkg package manager** este inclusă implicit în acest workload. Dacă lipsește: *Visual Studio Installer → Modify → Individual components → vcpkg package manager*.
- **Git**.

Nu trebuie instalat manual nimic altceva: SFML și GoogleTest se descarcă și se compilează automat.

### Clone și build

```bash
git clone <URL-ul repository-ului>
```

1. Deschide **`VallE.sln`** în Visual Studio.
2. Selectează configurația **Debug | x64**.
3. **Build → Build Solution** (`Ctrl+Shift+B`).

> **Primul build durează 5–15 minute** (și necesită internet), pentru că vcpkg compilează SFML, GoogleTest și dependențele lor. Rezultatul se păstrează în cache (`%LOCALAPPDATA%\vcpkg\archives`), deci build-urile următoare sunt rapide, inclusiv în alte clone ale repository-ului.

### Rulare

- **Jocul:** `VallE.UI` este proiectul de pornire → **F5**.
- **Testele:** *Test → Test Explorer → Run All*, sau rulează direct `out\bin\x64\Debug\VallE.Tests.exe`.

---

## Structura soluției

```
VallE.sln
├── VallE.Logic/            Bibliotecă statică – logica jocului (fără grafică)
│   ├── include/VallE/      API public: DOAR interfețe și enum-uri
│   └── src/                Implementare internă
├── VallE.UI/               Executabil SFML – afișare, input, sunet
├── VallE.Tests/            Executabil GoogleTest + GoogleMock
├── docs/                   Plan, diagrame UML (Visual Paradigm + PDF)
├── Cerinte/                Cerințele oficiale ale proiectului
├── Directory.Build.props   Setări comune de compilare pentru toate proiectele
├── Directory.Build.targets Integrarea vcpkg
└── vcpkg.json              Lista de dependințe (SFML, GoogleTest)
```

### Reguli de dependență (impuse de build)

```
VallE.UI    ──▶ VallE.Logic (doar include/, API-ul public)
VallE.Tests ──▶ VallE.Logic (include/ și src/)
VallE.Logic ──▶ nimic
```

- `VallE.Logic` are vcpkg **dezactivat**: un `#include <SFML/...>` în logică **nu compilează**.
- `VallE.UI` vede doar `VallE.Logic/include`; nu poate include clasele interne din `src/`.
- Logica comunică înapoi cu UI-ul prin pattern-ul **Observer** (interfețe definite în API, implementate în UI).

---

## Dependințe (vcpkg)

Dependințele sunt declarate în [`vcpkg.json`](vcpkg.json). Versiunile sunt fixate prin `builtin-baseline` (un commit din registrul vcpkg), deci toată echipa folosește exact aceleași versiuni:

| Bibliotecă | Versiune | Folosită în |
|---|---|---|
| SFML (graphics, window, audio) | 3.1.0 | `VallE.UI` |
| GoogleTest + GoogleMock | 1.18.0 | `VallE.Tests` |

**Adăugarea unei dependințe:** se adaugă numele pachetului în `vcpkg.json` (caută-l pe [vcpkg.io](https://vcpkg.io/en/packages)) și se face build. Nu se instalează nimic manual și nu se pun biblioteci în repository.

Toate bibliotecile sunt legate **static** (triplet `x64-windows-static-md`), deci executabilele nu au nevoie de DLL-uri alături.

**Unde ajung dependințele:** vcpkg lucrează în `%LOCALAPPDATA%\vcpkg\valle\` (în afara repository-ului), nu în folderul proiectului. Unele dependințe ale SFML (`freetype`, `harfbuzz`) nu se compilează dacă proiectul se află într-o cale cu **spații** sau **foarte lungă**. Așa, repository-ul poate fi clonat oriunde. Dacă vreodată vrei o reinstalare curată a dependințelor, șterge acel folder și dă Rebuild.

---

## Mod de lucru în echipă

- `main` este protejat: **nu se face push direct**, totul trece prin Pull Request cu cel puțin un review.
- Un branch per funcționalitate: `feature/<nume>`, `fix/<nume>`, `docs/<nume>`, `test/<nume>`.
- Înainte de PR: build fără warning-uri noi, testele trec, codul e formatat (`Ctrl+K, Ctrl+D`, configurat prin `.clang-format`).
- Mesaje de commit la imperativ, scurte: `Add jump physics`, `Fix enemy collision side`.

### Convenții de cod

- Interfețele încep cu `I` (`IGame`, `IGameObserver`); enum-urile sunt `enum class`.
- Nume complete și sugestive, fără abrevieri (`ResolveTileCollisions`, nu `resColl`).
- Fără cod duplicat: comportamentul comun se mută în clase de bază sau funcții comune.

---

## Predare

Arhiva pentru predare se generează **doar din fișierele urmărite de git**, deci fără fișiere generate (`out/`, `.vs/`, `vcpkg_installed/`):

```bash
git archive --format=zip --output=VallE.zip main
```

Diagramele (Use Case și Class) se exportă din Visual Paradigm în **PDF** și se pun în `docs/`.
