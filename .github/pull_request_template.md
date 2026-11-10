## Ce face acest PR

<!-- 1-3 propozitii: ce s-a schimbat si de ce. Leaga issue-ul daca exista (ex: Closes #12). -->

## Tip

- [ ] Functionalitate noua
- [ ] Bug fix
- [ ] Refactorizare
- [ ] Teste
- [ ] Documentatie / diagrame
- [ ] Infrastructura (build, vcpkg, configurari)

## Checklist

- [ ] Solutia compileaza in **Debug** si **Release** (x64), fara warning-uri noi
- [ ] Toate testele din `VallE.Tests` trec
- [ ] Am adaugat / actualizat teste pentru logica modificata
- [ ] `VallE.UI` nu contine logica de joc (doar afisare, input, sunet)
- [ ] `VallE.Logic` nu include nimic din SFML sau din `VallE.UI`
- [ ] API-ul public (`VallE.Logic/include/VallE`) contine doar interfete si enum-uri
- [ ] Fara cod duplicat; nume sugestive pentru clase, metode si variabile
- [ ] Codul este formatat (`Ctrl+K, Ctrl+D` in Visual Studio)
- [ ] Diagramele (Use Case / Class) sunt actualizate daca s-a schimbat structura
