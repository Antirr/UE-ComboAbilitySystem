# Data-driven combo ability (UE5 · C++ · GAS)

One Gameplay Ability Blueprint that plays any attack in a combo, with the attack data coming from a data asset.

![Combo attacks in play](Docs/combo.gif)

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

The ability uses the **Instanced Per Actor** instancing policy, so one ability object is cached and reused instead of a new one being spawned for every attack. The downside is that it makes changing what an activation does, like playing a different animation, harder. That is why the ability looks up its montage at activation instead of having it set beforehand.

## How it works

1. **Input**: the player controller calls `UGT_CombatComponent::ActivateAttack(ASC, bIsHeavy)`.
2. **Pick the row**: the component advances `ComboIndex` if the combo window is open (otherwise resets to 0), picks that row from the weapon's `UAttackingData` (light / heavy chains as Data Table rows of `FAbilityStruct`), remembers it as the current attack, and activates the row's ability by class. Crouching picks the sneak attack row instead.
3. **One ability**: every row points at the same ability, `GA_GTComboAttack` (a Blueprint on `UGameplayAbility`). Its instancing policy is **Instanced Per Actor**, so the same ability object is reused on every activation instead of a new one being created.
4. **Retrieve the montage**: because the instance is reused, the montage can't be baked into the ability. On activation it runs the **Retrieve Combo Data** task (`UAbilityTask_RetrievePlayMontage`), which reads the component's current attack row (light, heavy or sneak) and hands back the montage and play rate. The ability plays it with Play Montage And Wait.
5. **Combo window**: `UComboAnimNotify` (notify state on each attack montage) opens and closes `bCanCombo`; `UAttackAnimNotify` holds a gameplay tag for the duration of the attack.

![GA_GTComboAttack: Commit, Retrieve Combo Data, Play Montage And Wait, End Ability. Class defaults show Instanced Per Actor.](Docs/ga_combo.png)

## Iterations
1. **One ability per attack** (`GA_LightAttack1–5`): the tutorial approach, with a near-duplicate Blueprint for every attack in the chain.
2. **Data set before activation**: one `GA_Attack` whose montage was set from C++ before activating it. With a reused (Instanced Per Actor) ability, setting data on it from outside before activation was awkward.
3. **Montage retrieved by an ability task** (final): the ability fetches its own data on activation through Retrieve Combo Data, so the component only has to pick the row.

## What I would do differently
- Move the play rate (hard-coded to 1.2 in the task) into the data row, next to the montage, so each attack can set its own.
- Bring hit detection into the combo ability. The weapon trace lived in the older per-attack abilities and wasn't carried over to the final one.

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
  ThirdPerson/Blueprints/GA_GTComboAttack                   the one combo ability
  AbilitySystem/Abilities/Combat/Data/DA_AttackDataV2       attack data asset (light / heavy / sneak rows)
  AbilitySystem/Abilities/Combat/Data/DT_AbilityStructTest  data table: montage + ability per attack
```

## Not included
`AGTPlayerController` (input that calls `ActivateAttack`), the character Blueprint, and the attack montages and animations, which are built on marketplace assets. The included assets reference the montages, so they load with missing references outside the original project.
