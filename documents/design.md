# Core Design

Squids, they shoot ink towards the opposite direction they dash!

Ink costs, it stays in the water, but goes deeper and deeper by time passing, so they must be 
recovered.

Such recovery refills the ink 'tank' and may also heal a little bit (depending on how much the 
squid took back) if the squid keeps trying to retake ink for a longer time.

# Label
**direction** -> move (save the last if not active anymore)
[`move_speed`]

**dash** -> short and strong boost towards *direction* (even if non-active and just saved)
[`dash_force`, `dash_duration`, `dash_cooldown`]

**shoot** -> throw ink backwards when *dash*ing
[`ink_range`, `ink_speed`, `ink_damage`]

**retake** -> pull used ink back (refills 'tank') but stops the movement
[`retake_range`, `retake_limit`]

**heal** -> regains health points after reaching `retake_limit`
[`heal_multiplier`, `health_points`]


> TODO: define the values!!!
