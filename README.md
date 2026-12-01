# Data-driven combo ability (UE5 · C++ · GAS)

> TODO (you): one or two sentences. What it is, and why one ability instead of one ability per attack.

![TODO: GIF of a light/heavy combo chain in play](Docs/combo.gif)

| | |
|---|---|
| Engine | Unreal Engine 5.4 |
| Language | C++ / Blueprint |
| Systems | Gameplay Ability System, Data Assets, Data Tables, Anim Notify States, Ability Tasks |
| Project | GameplaySystemsTest (personal, 2025) |
| Role | Solo |

This repo holds the **combo source extracted from a larger test project**. It is not a standalone project and does not compile on its own (see [Not included](#not-included)).

## Goal
TODO (you)

## How it works
TODO (you): explain it in your words, ideally with a diagram. The runtime path:

1. **Input**: the player controller calls `UGT_CombatComponent::ActivateAttack(ASC, bIsHeavy)`.
2. **Pick the row**: the component advances `ComboIndex` if the combo window is open (otherwise resets to 0), picks that row from the weapon's `UAttackingData` (light / heavy chains as Data Table rows of `FAbilityStruct`), remembers it as the current attack, and activates the row's ability by class. Crouching picks the sneak attack row instead.
3. **One ability**: every row points at the same ability (`GA_Attack`, a Blueprint on `UGTMeleeAbility`). Its instancing policy is **Instanced Per Actor**, so the same ability object is reused on every activation instead of a new one being created.
4. **Retrieve the montage**: because the instance is reused, the montage can't be baked into the ability. On activation it runs the **Retrieve Combo Data** task (`UAbilityTask_RetrievePlayMontage`), which reads the component's current attack row (light, heavy or sneak) and hands back the montage and play rate, then plays it with Play Montage And Wait.
5. **Combo window**: `UComboAnimNotify` (notify state on the montage) opens and closes `bCanCombo`; `UAttackAnimNotify` holds a gameplay tag for the duration of the attack.
6. **Hits**: `UGTMeleeAbility::StartTraceDuringAnimation` sweeps a box between two weapon sockets on a timer and spawns an impact effect on hit. The timer is cleared in `EndAbility`, so the trace stops when the swing ends or is cancelled by the next combo attack.

![TODO: screenshot of GA_Attack graph](Docs/ga_attack.png)
![TODO: screenshot of DA_AttackData and the data table in the editor](Docs/da_attackdata.png)

## Key decisions
TODO (you)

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
    GTGameplayAbility                  base ability (Instanced Per Actor)
    Damage/GTDamageAbility             damage effect + damage type tags
    Damage/Melee/GTMeleeAbility        socket-based weapon trace, impact FX
    AbilityTasks/AbilityTask_RetrievePlayMontage   "Retrieve Combo Data"
    AnimNotifies/ComboAnimNotify       combo window
    AnimNotifies/AttackAnimNotify      tag held during the attack
```

## Not included
`AGTPlayerController` (input that calls `ActivateAttack`) and all `.uasset` content: the `GA_Attack` Blueprint, data assets, data tables and montages. The animations are marketplace assets.
