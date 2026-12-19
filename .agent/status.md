# Status — esphome-addressable-effects
> MàJ : 2026-12-19

**État :** collection d'effets adressables (stars, christmas, twinklefox, color twinkles,
eyes, lightning) ; compile sans avertissement en ESPHome 2026.10.
Corrigé le 2026-12-19 : après un effet Color Twinkles, une couleur unie ou l'extinction restaient
figées sur la dernière image (`stop()` n'appelait pas celui d'ESPHome) ; vérifié sur une guirlande.

**Prochaines étapes :**
- [ ] Valider `addressable_eyes` et `addressable_lightning` sur un vrai TX Ultimate (thème Halloween)
- [ ] Pousser sur `main` une fois le thème Halloween des TX validé (les TX tirent `@main`)
