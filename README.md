# Data-driven combo ability (UE5 · C++ · GAS)

One Gameplay Ability Blueprint that plays any attack in a combo, with the attack data coming from a data asset.

![TODO: GIF of a light/heavy combo chain in play](Docs/combo.gif)

| | |
|---|---|
| Engine | Unreal Engine 5.4 |
| Language | C++ / Blueprint |
| Systems | Gameplay Ability System, Ability Tasks, Data Assets, Data Tables, Anim Notify States |
| Project | GameplaySystemsTest (personal, 2025) |
| Role | Solo |

This repo holds the **combo code and assets extracted from a larger test project**. It is not a standalone project and does not compile on its own (see [Not included](#not-included)).

## Goal
Make it possible to use one Gameplay Ability Blueprint for any and all combo attacks, instead of creating multiple duplicate files with only slight changes for each attack in a combo. That duplicate approach is what I saw in a lot of tutorials, and I didn't like it. The data each attack needs comes from a simple data asset.

## Key decisions
I had multiple options for getting the attack data into the ability, such as a Gameplay Event or a Gameplay Task. In the end I went for a Gameplay Task (an Ability Task), because I was used to using those for other abilities from a course I had done, so it seemed the best option.

TODO (you): any other decisions, e.g. Instanced Per Actor, data table rows vs. one data asset per attack.

## How it works
TODO (you): explain it in your words, ideally with a diagram. The runtime path:

1. **Input**: the player controller calls `UGT_CombatComponent::ActivateAttack(ASC, bIsHeavy)`.
2. **Pick the row**: the component advances `ComboIndex` if the combo window is open (otherwise resets to 0), picks that row from the weapon's `UAttackingData` (light / heavy chains as Data Table rows of `FAbilityStruct`), remembers it as the current attack, and activates the row's ability by class. Crouching picks the sneak attack row instead.
3. **One ability**: every row points at the same ability, `GA_GTAbTaskTest` (a Blueprint on `UGameplayAbility`). Its instancing policy is **Instanced Per Actor**, so the same ability object is reused on every activation instead of a new one being created.
4. **Retrieve the montage**: because the instance is reused, the montage can't be baked into the ability. On activation it runs the **Retrieve Combo Data** task (`UAbilityTask_RetrievePlayMontage`), which reads the component's current attack row (light, heavy or sneak) and hands back the montage and play rate. The ability plays it with Play Montage And Wait.
5. **Combo window**: `UComboAnimNotify` (notify state on each attack montage) opens and closes `bCanCombo`; `UAttackAnimNotify` holds a gameplay tag for the duration of the attack.

![TODO: screenshot of the GA_GTAbTaskTest graph](Docs/ga_combo.png)
![TODO: screenshot of DA_AttackDataV2 and DT_AbilityStructTest in the editor](Docs/da_attackdata.png)

## Iterations
TODO (you): e.g. one ability per attack (`GA_LightAttack1–5`) → data injected before activation → montage retrieved by an ability task.

## What I would do differently
TODO (you)

## File map
```
Source/GameplaySystemsTest/
  ISComps/GT_CombatComponent           combo index, combo window flag, picks and activates the row
  Data/Combat/AttackingData            light / heavy chains + sneak attack, per weapon
  Data/StructsForAbilitySystem         FAbilityStruct row: montage + ability class
  AbilitySystem/Abilities/
    AbilityTasks/AbilityTask_RetrievePlayMontage   "Retrieve Combo Data"
    AnimNotifies/ComboAnimNotify       combo window
    AnimNotifies/AttackAnimNotify      tag held during the attack

Content/                               UE 5.4 assets, at their original paths
  ThirdPerson/Blueprints/GA_GTAbTaskTest                    the one combo ability
  AbilitySystem/Abilities/Combat/Data/DA_AttackDataV2       attack data asset (light / heavy / sneak rows)
  AbilitySystem/Abilities/Combat/Data/DT_AbilityStructTest  data table: montage + ability per attack
```

## Not included
`AGTPlayerController` (input that calls `ActivateAttack`), the character Blueprint, and the attack montages and animations, which are built on marketplace assets. The included assets reference the montages, so they load with missing references outside the original project.
