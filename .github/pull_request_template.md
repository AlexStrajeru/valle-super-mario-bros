## What does this PR do

<!-- 1-3 sentences: what changed and why. Link the issue if there is one (e.g. Closes #12). -->

## Type

- [ ] New feature
- [ ] Bug fix
- [ ] Refactoring
- [ ] Tests
- [ ] Documentation / diagrams
- [ ] Infrastructure (build, vcpkg, configuration)

## Checklist

- [ ] The solution builds in **Debug** and **Release** (x64) with no new warnings
- [ ] All tests in `VallE.Tests` pass
- [ ] I added / updated tests for the changed logic
- [ ] `VallE.UI` contains no game logic (only rendering, input, sound)
- [ ] `VallE.Logic` includes nothing from SFML or `VallE.UI`
- [ ] The public API (`VallE.Logic/include/VallE`) contains only interfaces and enums
- [ ] No duplicated code; meaningful names for classes, methods and variables
- [ ] The code is formatted (`Ctrl+K, Ctrl+D` in Visual Studio)
- [ ] The diagrams (Use Case / Class) are updated if the structure changed
