# Asset credits

Every file in `assets/` is listed here with its source and licence (implementation plan, section 9.2).
Original Nintendo sprites, sounds and music are copyrighted and must never be added to this repository.

Decision D1: a CC0 pack for the first milestone, original art later.

| File | Source | Licence |
|---|---|---|
| `levels/1-1.txt` | Written by the Vall-E team | Same as the project |

## Not files

- **Tiles and the menu logo** are generated in code (`VallE.UI/src/Tiles/`), so they need no credit.
- **Entity sprites** are placeholder shapes drawn in code (`Rendering/EntityRenderer.cpp`) until the CC0 atlases arrive.
- **Font:** none is shipped yet; `AssetManager::GetMenuFont` falls back to the Windows Arial font
  (`C:\Windows\Fonts\arial.ttf`), which is used from the system and not redistributed. Add a CC0 or OFL font as
  `fonts/menu.ttf` and list it here.
