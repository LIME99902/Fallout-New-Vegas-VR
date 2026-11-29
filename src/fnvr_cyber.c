/* ==== Cyberware: a ripperdoc, implant slots and implants =============================================================
   Included by fnvr.c (after the settings panel, whose overlay, drawing surface and pointer it shares).

   Hunter at the New Vegas Medical Clinic (FNVVRMC - Hunter.esp) is the ripperdoc: his chrome topic opens the cyberware screen over the
   dialogue (B closes it and the talk goes on). Every implant goes in a body slot; each costs caps and takes some of your
   body's capacity (more with Endurance and level). Most change your stats with the game's own ModAV; what each one
   changed is written down at the moment it's installed, so taking it out undoes exactly that, even if a later version
   changes the numbers. The installed list is kept beside each save (xNVSE's co-save) and cleared for a new game.

   Special implants: the Neural Core holds one active ability - squeeze both grips twice quickly to use it (slow time,
   berserk, or optical camo); the Backup Heart brings you back from near death; Shock Absorbers stop fall damage.
   Temporary boosts that are active when the game is saved are undone again when that save is loaded.

   Chrome perks (worked out from what's installed; shown on the ripperdoc screen):
   Both need Endurance 10 (at any level).
   - FULL BORG: every slot filled - 30% less damage taken (the game's own "damage to the player" multipliers x0.7).
   - CHROME OVERLOAD: with more chrome than your body can handle (over capacity), or as a full borg, every hit you land
     has a 2% chance to set it off, and over capacity every kill has a chance equal to how far over you are (20% over =
     20% per kill): for 20 seconds +50% damage dealt (the "damage by the player" multipliers x1.5),
     +50 damage resistance, +50% movement speed, and every kill heals 20% of your health and adds 3 seconds. The game's multipliers aren't part of a save, so
     they're put back whenever a game is left or loaded. Hits and kills come from xNVSE's own OnHit and OnDeath events. */

#define CY_MAXINST 40
#define CY_MAXMOD 4
enum { CY_CORE, CY_CORTEX, CY_OPTICS, CY_CIRC, CY_NERVE, CY_DERMAL, CY_SKEL, CY_IMMUNE, CY_ARMS, CY_HANDS, CY_LEGS, CY_NSLOT };
static const char *const g_cySlotName[CY_NSLOT] = { "NEURAL CORE", "CORTEX", "OPTICS", "CIRCULATORY", "NERVOUS", "DERMAL",
                                                    "SKELETON", "IMMUNE", "ARMS", "HANDS", "LEGS" };
static const int g_cySlotMax[CY_NSLOT] = { 1, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3 };   /* (one Neural Core: the grip squeeze sets off one ability) */
enum { CYS_NONE, CYS_HEART, CYS_SLOWMO, CYS_BERSERK, CYS_CAMO, CYS_NOFALL, CYS_DJUMP, CYS_MECH, CYS_LAUNCH, CYS_DASH, CYS_RAM, CYS_BLOOD, CYS_HACK, CYS_EYES };
typedef struct { const char *av; int amt; } CyMod;
typedef struct {
    const char *id; int slot; const char *name; int price, load, special;
    CyMod mod[CY_MAXMOD];
    const char *desc;
} CyImpl;
static const CyImpl g_cyCat[] = {
    { "core_overclock", CY_CORE, "Overclock Core", 6000, 10, CYS_SLOWMO, { { 0 } },
      "Squeeze both grips twice: the world slows to a crawl for 8 seconds while you keep moving. Recharges in 60 seconds." },
    { "core_berserk",   CY_CORE, "Berserker Core", 5000, 9, CYS_BERSERK, { { 0 } },
      "Squeeze both grips twice: for 12 seconds you shrug off hits (+25 damage resistance) and hit far harder up close (+25 melee and unarmed damage). Recharges in 60 seconds." },
    { "core_deck1",     CY_CORE, "Brain Dancer Deck Mk.1", 4000, 6, CYS_HACK, { { 0 } },
      "A netrunner's cyberdeck: quickhack people and robots (needs Cyber Eyes). 5 RAM, refills 1 RAM every 2 seconds. Scan (left grip + left trigger), point your gun hand, right stick picks, right trigger uploads: Reboot Optics 3, Weapon Glitch 3, Cyberpsychosis 5, Cyberware Malfunction 4 (5 s each), Rogue AI (a full deck: kills outright)." },
    { "core_deck2",     CY_CORE, "Brain Dancer Deck Mk.2", 6000, 7, CYS_HACK, { { 0 } },
      "A netrunner's cyberdeck: quickhack people and robots (needs Cyber Eyes). 7 RAM, refills 1 RAM every 2 seconds. Scan (left grip + left trigger), point your gun hand, right stick picks, right trigger uploads: Reboot Optics 3, Weapon Glitch 3, Cyberpsychosis 5, Cyberware Malfunction 4 (5 s each), Rogue AI (a full deck: kills outright)." },
    { "core_deck3",     CY_CORE, "Brain Dancer Deck Mk.3", 8500, 8, CYS_HACK, { { 0 } },
      "A netrunner's cyberdeck: quickhack people and robots (needs Cyber Eyes). 10 RAM, refills 1 RAM every 2 seconds. Scan (left grip + left trigger), point your gun hand, right stick picks, right trigger uploads: Reboot Optics 3, Weapon Glitch 3, Cyberpsychosis 5, Cyberware Malfunction 4 (5 s each), Rogue AI (a full deck: kills outright)." },
    { "core_deck4",     CY_CORE, "Brain Dancer Deck Mk.4", 12000, 9, CYS_HACK, { { 0 } },
      "A netrunner's cyberdeck: quickhack people and robots (needs Cyber Eyes). 15 RAM, refills 1 RAM every 2 seconds. Scan (left grip + left trigger), point your gun hand, right stick picks, right trigger uploads: Reboot Optics 3, Weapon Glitch 3, Cyberpsychosis 5, Cyberware Malfunction 4 (5 s each), Rogue AI (a full deck: kills outright)." },
    { "core_deck5",     CY_CORE, "Brain Dancer Deck Mk.5", 16000, 10, CYS_HACK, { { 0 } },
      "A netrunner's cyberdeck: quickhack people and robots (needs Cyber Eyes). 20 RAM, refills 5 RAM a second. Scan (left grip + left trigger), point your gun hand, right stick picks, right trigger uploads: Reboot Optics 3, Weapon Glitch 3, Cyberpsychosis 5, Cyberware Malfunction 4 (5 s each), Rogue AI (a full deck: kills outright)." },
    { "core_ghost",     CY_CORE, "Ghost Core", 5500, 8, CYS_CAMO, { { 0 } },
      "Squeeze both grips twice: optical camouflage bends light around you for 12 seconds - near invisible, like a Stealth Boy. Recharges in 90 seconds." },
    { "cortex_recall",  CY_CORTEX, "Recall Lattice", 1500, 3, CYS_NONE, { { "Science", 10 }, { "Medicine", 5 } },
      "A lattice of memory cells wired into your frontal lobe. Never forget a formula again." },
    { "cortex_tactic",  CY_CORTEX, "Tactician Chip", 2500, 4, CYS_NONE, { { "CritChance", 5 } },
      "Reads an enemy's stance and gait and marks the soft spots. More critical hits." },
    { "cortex_tongue",  CY_CORTEX, "Silver Tongue Coprocessor", 2000, 3, CYS_NONE, { { "Speech", 10 }, { "Barter", 10 } },
      "Micro-expression analysis whispered straight into your inner ear. Better deals, better lies." },
    { "cortex_ambidex", CY_CORTEX, "Ambidex Coprocessor", 4000, 5, CYS_NONE, { { "Guns", 5 }, { "MeleeWeapons", 5 } },
      "Splits your motor cortex so each hand runs on its own. Anyone else who carries one dual-wields: a second pistol, revolver, automatic rifle or one-handed blade in the other hand." },
    { "optics_hunter",  CY_OPTICS, "Hunter Lenses", 1800, 3, CYS_NONE, { { "Perception", 1 }, { "Guns", 5 } },
      "Replacement eyes with rangefinding and motion highlighting." },
    { "optics_ballist", CY_OPTICS, "Ballistic Overlay", 3500, 5, CYS_NONE, { { "Guns", 10 }, { "EnergyWeapons", 10 } },
      "Projects bullet drop and lead onto everything you look at." },
    { "optics_cyber",   CY_OPTICS, "Cyber Eyes", 3000, 3, CYS_EYES, { { "Perception", 1 } },
      "Full optical replacements with a scanning overlay. Hold the left grip and left trigger: everyone around you is outlined, and whoever you point your gun hand at shows their health. Needed to quickhack with a Brain Dancer Deck." },
    { "optics_threat",  CY_OPTICS, "Threat Scanner", 2200, 3, CYS_NONE, { { "Sneak", 10 }, { "CritChance", 2 } },
      "Tags anyone who's spotted you and where they're looking. Easier to stay hidden, easier to find the weak spot." },
    { "circ_heart",     CY_CIRC, "Synthetic Heart", 2500, 4, CYS_NONE, { { "Health", 50 } },
      "A pump that never tires. A lot more health." },
    { "circ_adrenal",   CY_CIRC, "Adrenal Pump", 2000, 3, CYS_NONE, { { "ActionPoints", 20 } },
      "Doses you with stimulant on demand. More action points." },
    { "circ_backup",    CY_CIRC, "Backup Heart", 7000, 8, CYS_HEART, { { 0 } },
      "When your health drops below 15%, a second heart kicks in and brings you back to full. Once every 5 minutes." },
    { "nerve_reflex",   CY_NERVE, "Reflex Weave", 3000, 4, CYS_NONE, { { "ActionPoints", 15 }, { "CritChance", 2 } },
      "Synthetic nerve fibre that fires faster than flesh." },
    { "nerve_steady",   CY_NERVE, "Steady Signal", 1500, 2, CYS_NONE, { { "Lockpick", 10 }, { "Repair", 10 } },
      "Filters the tremor out of your hands. Fine work comes easy." },
    { "nerve_pain",     CY_NERVE, "Pain Editor", 3500, 5, CYS_NONE, { { "DamageThreshold", 2 }, { "Health", 15 } },
      "Filters pain signals before they reach the brain. Small hits just don't register (+2 damage threshold)." },
    { "derm_plate",     CY_DERMAL, "Subdermal Plating", 3000, 5, CYS_NONE, { { "DamageResist", 10 } },
      "Overlapping ceramic plates under the skin. More damage resistance." },
    { "derm_thresh",    CY_DERMAL, "Ballistic Weave", 4500, 6, CYS_NONE, { { "DamageThreshold", 3 } },
      "Aramid mesh woven through the muscle. Shrugs off small hits completely (+3 damage threshold)." },
    { "derm_fire",      CY_DERMAL, "Thermal Mesh", 1500, 2, CYS_NONE, { { "FireResist", 25 } },
      "Heat-sinking filaments under the skin. Fire hurts a lot less." },
    { "skel_titan",     CY_SKEL, "Titanium Bones", 4000, 6, CYS_NONE, { { "CarryWeight", 50 }, { "Health", 25 } },
      "Every bone laced with titanium. Carry far more, take more punishment." },
    { "skel_spine",     CY_SKEL, "Spinal Brace", 2500, 4, CYS_NONE, { { "CarryWeight", 25 }, { "DamageResist", 5 } },
      "A carbon brace fused along the spine. Carry more, stand up to more." },
    { "skel_lattice",   CY_SKEL, "Bone Lattice", 3000, 4, CYS_NONE, { { "Health", 40 } },
      "A polymer lattice grown through the marrow. Bones that bend instead of breaking." },
    { "imm_filter",     CY_IMMUNE, "Toxin Filter", 1500, 2, CYS_NONE, { { "PoisonResist", 30 }, { "RadResist", 20 } },
      "A synthetic liver and lymph filter. Poison and radiation hurt less." },
    { "imm_rad",        CY_IMMUNE, "Rad Sponge", 2000, 3, CYS_NONE, { { "RadResist", 40 } },
      "A chelating gland that soaks up radiation before it settles in your cells." },
    { "imm_venom",      CY_IMMUNE, "Antivenom Gland", 1800, 2, CYS_NONE, { { "PoisonResist", 40 } },
      "Brews antivenom on the spot. Cazador and radscorpion stings hurt far less." },
    { "arm_kinetic",    CY_ARMS, "Arm Blades: Kinetic", 5000, 7, CYS_NONE, { { "UnarmedDamage", 15 } },
      "Serrated blades that rise out of your forearms. (Their arm model and deploy come in the next update - for now: +15 unarmed damage.)" },
    { "arm_thermal",    CY_ARMS, "Arm Blades: Thermal", 6500, 8, CYS_NONE, { { "UnarmedDamage", 12 }, { "FireResist", 10 } },
      "Blades with heating elements along the edge, in both forearms: +12 unarmed damage, a burn on every hit and a 30% chance to set them on fire." },
    { "arm_shock",      CY_ARMS, "Arm Blades: Shock", 6500, 8, CYS_NONE, { { "UnarmedDamage", 12 } },
      "Blades that arc with current. (Arm model and shock effect come in the next update - for now: +12 unarmed damage.)" },
    { "arm_toxin",      CY_ARMS, "Arm Blades: Toxin", 6500, 8, CYS_NONE, { { "UnarmedDamage", 12 }, { "PoisonResist", 10 } },
      "Blades that weep venom. (Arm model and poison effect come in the next update - for now: +12 unarmed damage.)" },
    { "arm_mech",       CY_ARMS, "Mech Arms", 9000, 9, CYS_MECH, { { "Strength", 4 }, { "UnarmedDamage", 40 } },
      "Heavy hydraulic arms. +4 Strength, +40 unarmed damage per fist. Grab someone to knock them off their feet and throw them (robots, deathclaws and other giants need Strength 10); grab with both hands and pull to rip a limb off; a punch to the chest sends them flying. (Their own bigger arm model comes in a later update.)" },
    { "arm_hydraulic",  CY_ARMS, "Hydraulic Forearms", 3000, 5, CYS_NONE, { { "MeleeDamage", 10 } },
      "Hydraulic rams along both forearms. Every swing of a melee weapon lands harder (+10 melee damage)." },
    /* one arm at a time (left and right can differ - a mantis blade on one, a Mech Arm on the other): half the price and
       capacity of a pair, and the fist's own damage goes to that hand only (FNVR deals it where the blow lands) */
    { "arm_kinetic_l",  CY_ARMS, "Arm Blade: Kinetic (left)", 2500, 4, CYS_NONE, { { 0 } }, "A serrated blade rising out of the left forearm: +15 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_kinetic_r",  CY_ARMS, "Arm Blade: Kinetic (right)", 2500, 4, CYS_NONE, { { 0 } }, "A serrated blade rising out of the right forearm: +15 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_thermal_l",  CY_ARMS, "Arm Blade: Thermal (left)", 3250, 4, CYS_NONE, { { "FireResist", 5 } }, "A heated blade in the left forearm: +12 damage to that hand's blows, a burn on every hit and a 30% chance to set them on fire. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_thermal_r",  CY_ARMS, "Arm Blade: Thermal (right)", 3250, 4, CYS_NONE, { { "FireResist", 5 } }, "A heated blade in the right forearm: +12 damage to that hand's blows, a burn on every hit and a 30% chance to set them on fire. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_shock_l",    CY_ARMS, "Arm Blade: Shock (left)", 3250, 4, CYS_NONE, { { 0 } }, "An arcing blade in the left forearm: +12 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_shock_r",    CY_ARMS, "Arm Blade: Shock (right)", 3250, 4, CYS_NONE, { { 0 } }, "An arcing blade in the right forearm: +12 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_toxin_l",    CY_ARMS, "Arm Blade: Toxin (left)", 3250, 4, CYS_NONE, { { "PoisonResist", 5 } }, "A venom blade in the left forearm: +12 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_quickie_l",  CY_ARMS, "Quickie (left) - LEGENDARY", 6000, 5, CYS_NONE, { { "EnergyResist", 5 } }, "A legendary mantis blade with a netrunner's daemon in the edge: +20 damage to that hand's blows, and a 30% chance on every hit to upload Cyberware Malfunction - their chrome shuts off for 5 s, a jolt shocks them and stuns them for a second. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_quickie_r",  CY_ARMS, "Quickie (right) - LEGENDARY", 6000, 5, CYS_NONE, { { "EnergyResist", 5 } }, "A legendary mantis blade with a netrunner's daemon in the edge: +20 damage to that hand's blows, and a 30% chance on every hit to upload Cyberware Malfunction - their chrome shuts off for 5 s, a jolt shocks them and stuns them for a second. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_toxin_r",    CY_ARMS, "Arm Blade: Toxin (right)", 3250, 4, CYS_NONE, { { "PoisonResist", 5 } }, "A venom blade in the right forearm: +12 damage to that hand's blows. Praying Mantis (AGI 10, END 10): every hit stacks a bleed that heals you and bleeds them harder." },
    { "arm_mech_l",     CY_ARMS, "Mech Arm (left)", 4500, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic left arm: +2 Strength, +40 damage to that fist (twice that at Unarmed 100). Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast. It grabs people off their feet and throws them, a punch with it to the chest sends them flying, and with both hands on someone it rips a limb off. Robots, deathclaws and giants need Strength 10." },
    { "arm_mechthunder_l", CY_ARMS, "Thunder Cannon (left) - LEGENDARY", 9000, 6, CYS_MECH, { { "Strength", 2 } },
      "A legendary Mech Arm with a capacitor bank in the forearm: +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and a 20% chance on every hit to discharge - 100 electric damage to them and to every enemy within 6 m. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast. Everything a Mech Arm does: grab and throw, chest punches, ripping limbs off." },
    { "arm_mechthunder_r", CY_ARMS, "Thunder Cannon (right) - LEGENDARY", 9000, 6, CYS_MECH, { { "Strength", 2 } },
      "A legendary Mech Arm with a capacitor bank in the forearm: +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and a 20% chance on every hit to discharge - 100 electric damage to them and to every enemy within 6 m. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast. Everything a Mech Arm does: grab and throw, chest punches, ripping limbs off." },
    { "arm_mech_r",     CY_ARMS, "Mech Arm (right)", 4500, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic right arm: +2 Strength, +40 damage to that fist (twice that at Unarmed 100). Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast. It grabs people off their feet and throws them, a punch with it to the chest sends them flying, and with both hands on someone it rips a limb off. Robots, deathclaws and giants need Strength 10." },
    { "arm_mechblade_l", CY_ARMS, "Mech Arm: Bladed (left)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic left arm with razor edges along the knuckles: hits leave them bleeding. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechblade_r", CY_ARMS, "Mech Arm: Bladed (right)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic right arm with razor edges along the knuckles: hits leave them bleeding. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechthermal_l", CY_ARMS, "Mech Arm: Thermal (left)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic left arm with heated knuckle plates: hits set them burning. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechthermal_r", CY_ARMS, "Mech Arm: Thermal (right)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic right arm with heated knuckle plates: hits set them burning. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechshock_l", CY_ARMS, "Mech Arm: Electric (left)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic left arm with arcing knuckle plates: hits shock them. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechshock_r", CY_ARMS, "Mech Arm: Electric (right)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic right arm with arcing knuckle plates: hits shock them. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechtoxic_l", CY_ARMS, "Mech Arm: Toxic (left)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic left arm with venom-fed knuckle spikes: hits poison them. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_mechtoxic_r", CY_ARMS, "Mech Arm: Toxic (right)", 5000, 5, CYS_MECH, { { "Strength", 2 } },
      "A heavy hydraulic right arm with venom-fed knuckle spikes: hits poison them. +2 Strength, +40 damage to that fist (twice that at Unarmed 100), and all a Mech Arm does: grab and throw people, chest punches that send them flying, ripping limbs off with both hands. Cyber Gorilla (STR 10, END 10): up to +100% from fast swings and moving fast." },
    { "arm_launchjack_l", CY_ARMS, "Jack's Favorite (left) - LEGENDARY", 10000, 6, CYS_LAUNCH, { { 0 } },
      "A legendary left-forearm launcher rebuilt into a laser: make a fist (grip) and hold the trigger - a beam at 1200 shots a minute that sets what it hits burning, for up to 6 seconds of fire, then a 6 second recharge. Every bolt has a 0.05% chance to upload Rogue AI into whoever it's aimed at - a person or robot dies outright." },
    { "arm_launchjack_r", CY_ARMS, "Jack's Favorite (right) - LEGENDARY", 10000, 6, CYS_LAUNCH, { { 0 } },
      "A legendary right-forearm launcher rebuilt into a laser: make a fist (grip) and hold the trigger - a beam at 1200 shots a minute that sets what it hits burning, for up to 6 seconds of fire, then a 6 second recharge. Every bolt has a 0.05% chance to upload Rogue AI into whoever it's aimed at - a person or robot dies outright." },
    { "arm_launchfrag_l", CY_ARMS, "Launcher: Frag (left)", 4000, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the left forearm: explosive mini-rockets. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchfrag_r", CY_ARMS, "Launcher: Frag (right)", 4000, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the right forearm: explosive mini-rockets. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchthermal_l", CY_ARMS, "Launcher: Thermal (left)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the left forearm: incendiary mini-rockets: the blast sets everyone in it burning. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchthermal_r", CY_ARMS, "Launcher: Thermal (right)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the right forearm: incendiary mini-rockets: the blast sets everyone in it burning. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchshock_l", CY_ARMS, "Launcher: Electric (left)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the left forearm: shock mini-rockets: the blast shocks everyone in it and stuns robots. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchshock_r", CY_ARMS, "Launcher: Electric (right)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the right forearm: shock mini-rockets: the blast shocks everyone in it and stuns robots. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchtoxic_l", CY_ARMS, "Launcher: Toxic (left)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the left forearm: gas mini-rockets: the blast poisons everyone in it. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchtoxic_r", CY_ARMS, "Launcher: Toxic (right)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the right forearm: gas mini-rockets: the blast poisons everyone in it. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchshrapnel_l", CY_ARMS, "Launcher: Shrapnel (left)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the left forearm: shrapnel mini-rockets: everyone in the blast bleeds. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_launchshrapnel_r", CY_ARMS, "Launcher: Shrapnel (right)", 4500, 5, CYS_LAUNCH, { { 0 } },
      "A rocket launcher that folds out of the right forearm: shrapnel mini-rockets: everyone in the blast bleeds. Make a fist (grip), then pull the trigger: 3 rockets, one per pull, 70 explosive damage each (twice that at Explosives 100); it refills itself in 20 seconds (5 at Explosives 100). Missile Barrage (LCK 10, END 10): 5 rockets, kills can refund them." },
    { "arm_grapple_l", CY_ARMS, "Grapple Arm (left)", 1000, 2, CYS_NONE, { { 0 } },
      "A grappling line that fires out of the left wrist. Make a fist (grip), then pull the trigger: it pulls you to where your hand points, or hooks a person and drags them to you - they arrive taking 50 damage and bleeding." },
    { "arm_grapple_r", CY_ARMS, "Grapple Arm (right)", 1000, 2, CYS_NONE, { { 0 } },
      "A grappling line that fires out of the right wrist. Make a fist (grip), then pull the trigger: it pulls you to where your hand points, or hooks a person and drags them to you - they arrive taking 50 damage and bleeding." },
    { "arm_ram",        CY_ARMS, "More RAM, Please", 3000, 3, CYS_RAM, { { 0 } },
      "Extra memory banks wired along the forearm. Every kill takes 1 second off your Neural Core ability's cooldown." },
    { "arm_blood",      CY_ARMS, "Blood Driver", 3500, 4, CYS_BLOOD, { { 0 } },
      "Micro-pumps in the forearm drink from every blow. Each melee or unarmed hit that lands heals you 3% of your health." },
    { "arm_recoil",     CY_ARMS, "Recoil Dampers", 2500, 4, CYS_NONE, { { "Guns", 8 } },
      "Shock absorbers in the elbow and shoulder joints soak up every kick." },
    { "hand_knuckle",   CY_HANDS, "Ripper Knuckles", 1500, 2, CYS_NONE, { { "UnarmedDamage", 8 } },
      "Tungsten knuckle caps. Punches land harder." },
    { "hand_link",      CY_HANDS, "Smart-Link Palms", 2500, 3, CYS_NONE, { { "Guns", 5 }, { "EnergyWeapons", 5 } },
      "Contacts in your palms talk to your gun. Steadier, more accurate shooting." },
    { "hand_grip",      CY_HANDS, "Grip Servos", 2000, 3, CYS_NONE, { { "MeleeWeapons", 10 }, { "Unarmed", 10 } },
      "Servos in every finger joint. Your grip never slips, your strikes land true." },
    { "leg_sprint",     CY_LEGS, "Sprint Pistons", 2500, 4, CYS_NONE, { { "SpeedMult", 10 } },
      "Hydraulic assists in the calves. You move 10% faster." },
    { "leg_jump",       CY_LEGS, "Kinetic Calves", 4500, 6, CYS_DJUMP, { { 0 } },
      "Stored-energy actuators in your calves. Press jump again in mid-air to jump a second time." },
    { "leg_dash",       CY_LEGS, "Dash Actuators", 5000, 5, CYS_DASH, { { 0 } },
      "Explosive-burst pistons in your thighs. Hold the right grip and press jump to dash about 5 feet the way your left stick points (forward with the stick at rest), on the ground or in the air. Each dash costs 20 Action Points." },
    { "leg_absorb",     CY_LEGS, "Shock Absorbers", 3000, 4, CYS_NOFALL, { { 0 } },
      "Dampers in your knees and ankles. Falls never hurt you." },
};
enum { CY_NCAT = sizeof g_cyCat / sizeof g_cyCat[0] };

typedef struct { char av[20]; int32_t amt; } CySavedMod;
typedef struct { char id[24]; int32_t n; CySavedMod m[CY_MAXMOD]; } CyInst;
static CyInst g_cyInst[CY_MAXINST]; static int g_cyN = 0;
static CySavedMod g_cyTemp[8]; static int g_cyTempN = 0;          /* an active ability's boosts, undone when it ends */
static CySavedMod g_cyCoTemp[4]; static int g_cyCoTempN = 0;     /* Chrome Overload's boosts */
static CySavedMod g_cyRevert[12]; static int g_cyRevertN = 0;     /* boosts that were active when the loaded save was made */
static volatile LONG g_cyHits = 0, g_cyKills = 0, g_cyKillsL = 0;                  /* (from xNVSE's events: hits and kills by you, not handled yet) */
static volatile bool g_cyJumpEdge = false;
static bool g_cyBrainOk = false;   /* (Cyber Brained: Intelligence 10, Endurance 10) */
static bool g_cyBorg = false, g_cyCO = false; static double g_cyCOEnd = 0, g_cyCOReady = 0;
static bool g_cyAtDoc = false;                                     /* talking to the ripperdoc right now */
static volatile bool g_cyActivate = false;
static volatile int g_cyHackStep = 0; static volatile bool g_cyHackFire = false;   /* (scanning: the right stick steps through the quickhacks, the right trigger uploads) */
static void Cy_HackOpen(void);                         /* the two-squeeze gesture happened */
static NVSESerializationInterface *g_ser = NULL;
static int g_cyCapsShown = 0, g_cyCapShown = 36, g_cyEnd = 0, g_cyPlvShown = 1;
static void Ce_Event(void *attacker, void *victim, bool kill);
/* Baptism by Fire (FNVVRMC - Cyberware.esp's perk, for killing Joshua Graham after meeting him): fire damage you deal heals
   you 50% of it; each heal +10% fire damage for 5 s (10 stacks max), and while that lasts thermal chrome arms always ignite */
static bool g_cyBaptism = false; static int g_cyFireStacks = 0; static double g_cyFireUntil = 0, g_cyFireAt = 0;
static float g_cyFireDealt = 0;   /* (fire damage from arm blows and their burns, not healed from yet) */
static void *g_cyLaunchWeap = NULL, *g_cyLaserWeap = NULL;
static bool Cy_FireHot(void) { return g_cyBaptism && g_cyFireStacks > 0 && QpcMs() < g_cyFireUntil; }
static float Cy_FireMult(void) { return Cy_FireHot() ? 1.0f + 0.1f * (float)g_cyFireStacks : 1.0f; }
static void *volatile g_cyFHit[32]; static volatile LONG g_cyFHitW = 0, g_cyFHitR = 0;     /* (whoever you hit - for Baptism by Fire) */
static void *volatile g_cyPKill[16]; static volatile LONG g_cyPKillW = 0, g_cyPKillR = 0;  /* (whoever you killed - Joshua Graham?) */
static bool g_cyHeart2 = false;   /* (Hunter's companion perk, Second Heart, held) */
static bool g_cyFixStats = false;   /* (after a load: stat changes chrome should have made but didn't - added now) */
static int g_cyGen = 0;   /* (bumped each time a game is loaded or left: per-game state starts over) */
static int g_cyDocPend = 0;   /* (a ripperdoc to open once the talk ends: 1 Hunter, 2 Judas) */
static bool g_cyHunterDisc = false, g_cyDocHunter = false;   /* (half price on Hunter's chrome; the ripperdoc open is Hunter's) */
#define Cy_Price(c) (g_cyHunterDisc && g_cyDocHunter ? (c)->price / 2 : (c)->price)
#define CY_PERK_END 10   /* Endurance needed for the chrome perks (any level) */                   /* (read on the game's thread, shown by the panel) */
static void Cyber_Open(bool atDoc);

/* the arm weapons: blades and Mech Arms. Those with _l / _r go on one arm; the old pairs (arm_kinetic, arm_mech...) are
   no longer sold but still work in saves that have them (and enemies carry them) */
static bool Cy_ArmWeapon(const char *id) { return !strncmp(id, "arm_kinetic", 11) || !strncmp(id, "arm_thermal", 11) || !strncmp(id, "arm_shock", 9) || !strncmp(id, "arm_toxin", 9) || !strncmp(id, "arm_mech", 8) || !strncmp(id, "arm_launch", 10) || !strncmp(id, "arm_grapple", 11) || !strncmp(id, "arm_quickie", 11); }
static int Cy_ArmSide(const char *id)   /* 0 left, 1 right, 2 both (the old pairs), -1 not an arm weapon */
{
    if (!Cy_ArmWeapon(id)) return -1;
    size_t n = strlen(id); return n > 2 && id[n - 2] == '_' ? (id[n - 1] == 'l' ? 0 : id[n - 1] == 'r' ? 1 : 2) : 2;
}
static float Cy_ArmBonus(const char *id)   /* (a one-arm weapon's damage to that hand's blows) */
{
    return !strncmp(id, "arm_mech", 8) ? 40.0f : !strncmp(id, "arm_quickie", 11) ? 20.0f : !strncmp(id, "arm_kinetic", 11) ? 15.0f : 12.0f;
}
static int Cy_ArmFx(const char *id)   /* an arm weapon's effect on what it hits: 0 none, 1 burning, 2 shock, 3 poison, 4 bleeding */
{
    if (strstr(id, "thermal")) return 1;
    if (strstr(id, "shock")) return 2;
    if (strstr(id, "toxi")) return 3;   /* (toxin blades, toxic fists) */
    if (!strncmp(id, "arm_mechblade", 13)) return 4;
    return 0;
}
static int Cy_LaunchKind(const char *id)   /* 0 frag, 1 thermal, 2 electric, 3 toxic, 4 shrapnel */
{
    return strstr(id, "jack") ? 5 : strstr(id, "thermal") ? 1 : strstr(id, "shock") ? 2 : strstr(id, "toxic") ? 3 : strstr(id, "shrapnel") ? 4 : 0;
}
static const CyImpl *Cy_Find(const char *id) { for (int i = 0; i < CY_NCAT; i++) if (!strcmp(g_cyCat[i].id, id)) return &g_cyCat[i]; return NULL; }
static int Cy_InstIdx(const char *id) { for (int i = 0; i < g_cyN; i++) if (!strcmp(g_cyInst[i].id, id)) return i; return -1; }
static int Cy_SlotUsed(int slot) { int n = 0; for (int i = 0; i < g_cyN; i++) { const CyImpl *c = Cy_Find(g_cyInst[i].id); if (c && c->slot == slot) n++; } return n; }
static int Cy_LoadUsed(void) { int n = 0; for (int i = 0; i < g_cyN; i++) { const CyImpl *c = Cy_Find(g_cyInst[i].id); if (c) n += c->load; } return n; }
static bool Cy_Has(int special) { for (int i = 0; i < g_cyN; i++) { const CyImpl *c = Cy_Find(g_cyInst[i].id); if (c && c->special == special) return true; } return false; }
static bool Cy_HasDash(void) { return Cy_Has(CYS_DASH); }
static const CyImpl *Cy_Core(void) { for (int i = 0; i < g_cyN; i++) { const CyImpl *c = Cy_Find(g_cyInst[i].id); if (c && c->slot == CY_CORE) return c; } return NULL; }

/* ---- the game's own script commands (compiled once each) ---- */
static void *Cy_Compile(const char *src)
{
    if (!g_scriptIntf || !g_scriptIntf->CompileScript) return NULL;
    void *s = g_scriptIntf->CompileScript(src);
    if (!s) {   /* (the whole script, one line at a time, so the refused one can be fixed) */
        char flat[1600]; size_t k = 0;
        for (const char *c = src; *c && k + 3 < sizeof flat; c++) { if (*c == '\n') { flat[k++] = ' '; flat[k++] = '|'; flat[k++] = ' '; } else flat[k++] = *c; }
        flat[k] = 0; Log("Cyberware: the game wouldn't take a script command: %s", flat);
    }
    return s;
}
static bool Cy_CallNum(void *scr, int nArgs, int a1, double *out)
{
    typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
    if (!scr || !g_scriptIntf || !g_scriptIntf->CallFunction || !GetPlayer()) return false;
    struct { double num; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
    bool ok = nArgs ? ((CallFn_t)g_scriptIntf->CallFunction)(scr, GetPlayer(), NULL, &res, 1, a1)
                    : ((CallFn_t)g_scriptIntf->CallFunction)(scr, GetPlayer(), NULL, &res, 0);
    if (out) *out = ok && res.type == 1 ? res.num : 0.0;
    return ok;
}
/* one stat changed by amt (player.ModAV <stat> amt); false if the game doesn't know the stat */
static bool Cy_ModAV(const char *av, int amt)
{
    static struct { char av[20]; void *scr; bool bad; } cache[40]; static int n = 0;
    int k = 0; for (; k < n; k++) if (!strcmp(cache[k].av, av)) break;
    if (k == n) {
        if (n >= 40) return false;
        snprintf(cache[n].av, sizeof cache[n].av, "%s", av);
        char src[160]; snprintf(src, sizeof src, "int fnviV\nBegin Function { fnviV }\nplayer.ModAV %s fnviV\nSetFunctionValue 1\nEnd\n"   /* (a value back: without one the call counted as failed - no chrome ever changed a stat; 2.18.16) */, av);
        cache[n].scr = Cy_Compile(src); cache[n].bad = !cache[n].scr; n++;
    }
    if (cache[k].bad) return false;
    return Cy_CallNum(cache[k].scr, 1, amt, NULL);
}
static int Cy_Caps(void)
{
    static void *s = NULL; if (!s) s = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetItemCount Caps001\nSetFunctionValue fnviV\nEnd\n");
    double v = 0; return Cy_CallNum(s, 0, 0, &v) ? (int)v : 0;
}
static void Cy_CapsChange(int amt)
{
    static void *take = NULL, *give = NULL;
    if (!take) take = Cy_Compile("int fnviV\nBegin Function { fnviV }\nplayer.RemoveItem Caps001 fnviV 1\nEnd\n");
    if (!give) give = Cy_Compile("int fnviV\nBegin Function { fnviV }\nplayer.AddItem Caps001 fnviV 1\nEnd\n");
    if (amt < 0) Cy_CallNum(take, 1, -amt, NULL); else if (amt > 0) Cy_CallNum(give, 1, amt, NULL);
}
static int Cy_Capacity(void)   /* 16 + Endurance x 4 + your level */
{
    static void *s = NULL; if (!s) s = Cy_Compile("int fnviV\nint fnviE\nBegin Function { }\nset fnviE to player.GetAV Endurance\nset fnviV to player.GetLevel\nset fnviV to fnviE * 4 + fnviV\nSetFunctionValue fnviV\nEnd\n");
    double v = 0;
    if (s && Cy_CallNum(s, 0, 0, &v) && v > 0) return 16 + (int)v;
    return 36;
}
static int Cy_Endurance(void)   /* (without chems if the game can say so) */
{
    static void *s = NULL; static bool tried = false;
    if (!tried) { tried = true; s = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetPermanentActorValue Endurance\nSetFunctionValue fnviV\nEnd\n");
        if (!s) s = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetAV Endurance\nSetFunctionValue fnviV\nEnd\n"); }
    double v = 0; return Cy_CallNum(s, 0, 0, &v) ? (int)v : 0;
}
static int Cy_LoadUsed(void);
static int Cy_OverPct(void)   /* how far over capacity, in % (0 when not over; at most 100) */
{
    int cap = g_cyCapShown > 0 ? g_cyCapShown : 1, used = Cy_LoadUsed();
    if (used <= cap) return 0;
    int p = (used - cap) * 100 / cap; return p > 100 ? 100 : p < 1 ? 1 : p;
}
static int Cy_PlayerLevel(void)
{
    static void *s = NULL; if (!s) s = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetLevel\nSetFunctionValue fnviV\nEnd\n");
    double v = 0; return Cy_CallNum(s, 0, 0, &v) && v >= 1 ? (int)v : 1;
}
static void Cy_Refresh(void) { if (g_inGameplay && GetPlayer()) { g_cyCapsShown = Cy_Caps(); g_cyCapShown = Cy_Capacity(); g_cyEnd = Cy_Endurance(); g_cyPlvShown = Cy_PlayerLevel(); } }
static double Cy_HealthFrac(void)
{
    static void *s = NULL; if (!s) s = Cy_Compile("float fnvfV\nBegin Function { }\nset fnvfV to player.GetHealthPercentage\nSetFunctionValue fnvfV\nEnd\n");
    double v = -1; if (!Cy_CallNum(s, 0, 0, &v)) return -1;
    return v > 1.5 ? v / 100.0 : v;
}
static void Cy_HealFull(void)
{
    static void *s = NULL; if (!s) s = Cy_Compile("Begin Function { }\nplayer.RestoreAV Health 10000\nEnd\n");
    Cy_CallNum(s, 0, 0, NULL);
}

/* the game's damage multipliers for each difficulty: 0 = damage BY the player, 1 = damage TO the player. Read once, then
   set to the original x mult (never saved with a game - put back on every load and exit) */
static const char *const g_cyDiff[5] = { "VE", "E", "N", "H", "VH" };
static float g_cyGsOrig[2][5]; static bool g_cyGsHave = false; static float g_cyGsMult[2] = { 1.0f, 1.0f };
static bool Cy_GsRead(void)
{
    static bool failed = false;
    if (g_cyGsHave) return true;
    if (failed) return false;
    for (int w = 0; w < 2; w++) for (int k = 0; k < 5; k++) {
        char src[200]; snprintf(src, sizeof src, "float fnvfV\nBegin Function { }\nset fnvfV to GetNumericGameSetting \"fDiffMultHP%sPC%s\"\nSetFunctionValue fnvfV\nEnd\n", w ? "To" : "By", g_cyDiff[k]);
        void *scr = Cy_Compile(src); double v = 0;
        if (!scr || !Cy_CallNum(scr, 0, 0, &v) || !(v > 0.0)) { Log("Cyberware: couldn't read the game's damage setting fDiffMultHP%sPC%s - Full Borg and Chrome Overload damage won't work", w ? "To" : "By", g_cyDiff[k]); failed = true; return false; }
        g_cyGsOrig[w][k] = (float)v;
    }
    g_cyGsHave = true;
    Log("Cyberware: damage settings by you %.2f/%.2f/%.2f/%.2f/%.2f, to you %.2f/%.2f/%.2f/%.2f/%.2f", g_cyGsOrig[0][0], g_cyGsOrig[0][1], g_cyGsOrig[0][2], g_cyGsOrig[0][3], g_cyGsOrig[0][4],
        g_cyGsOrig[1][0], g_cyGsOrig[1][1], g_cyGsOrig[1][2], g_cyGsOrig[1][3], g_cyGsOrig[1][4]);
    return true;
}
static void Cy_GsSet(int w, float mult)
{
    static void *scr[2][5];
    if (fabsf(mult - g_cyGsMult[w]) < 1e-4f) return;
    if (!Cy_GsRead()) return;
    for (int k = 0; k < 5; k++) {
        if (!scr[w][k]) { char src[220]; snprintf(src, sizeof src, "int fnviV\nfloat fnvfV\nBegin Function { fnviV }\nset fnvfV to fnviV / 10000\nSetNumericGameSetting \"fDiffMultHP%sPC%s\" fnvfV\nEnd\n", w ? "To" : "By", g_cyDiff[k]); scr[w][k] = Cy_Compile(src); }
        Cy_CallNum(scr[w][k], 1, (int)lroundf(g_cyGsOrig[w][k] * mult * 10000.0f), NULL);
    }
    g_cyGsMult[w] = mult;
    Log("Cyberware: damage %s you x%.2f", w ? "to" : "by", mult);
}
static void Cy_HealPct(int pct)
{
    static void *s = NULL;
    if (!s) s = Cy_Compile("int fnviP\nfloat fnvfC\nfloat fnvfP\nfloat fnvfM\nBegin Function { fnviP }\nset fnvfC to player.GetAV Health\nset fnvfP to player.GetHealthPercentage\nif fnvfP > 1.5\nset fnvfP to fnvfP / 100\nendif\nif fnvfP > 0.01\nset fnvfM to fnvfC / fnvfP * fnviP / 100\nplayer.RestoreAV Health fnvfM\nendif\nEnd\n");
    Cy_CallNum(s, 1, pct, NULL);
}

/* ---- installing and removing ---- */
static void Cy_Buzz(int us) { for (int h = 0; h < 2; h++) if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, (unsigned short)us); }
static bool Cy_CanInstallHere(void) { return g_cyOn && (g_cyAtDoc || g_cyAnywhere); }   /* (not with cyberware off or the add-on missing) */
static const char *Cy_Install(const CyImpl *c)
{
    static char why[320];
    if (!Cy_CanInstallHere()) return "Only a ripperdoc can do that - see Hunter at the New Vegas Medical Clinic";
    if (Cy_InstIdx(c->id) >= 0) return "Already installed";
    if (g_cyN >= CY_MAXINST) return "No room for more implants";
    {   int sd = Cy_ArmSide(c->id);   /* one arm weapon per arm (blade or Mech Arm) */
        if (sd >= 0) for (int i = 0; i < g_cyN; i++) { int so = Cy_ArmSide(g_cyInst[i].id); const CyImpl *o = Cy_Find(g_cyInst[i].id);
            if (so >= 0 && o && (so == sd || so == 2 || sd == 2)) { snprintf(why, sizeof why, "That arm already has %s - one arm weapon per arm", o->name); return why; } } }
    if (Cy_SlotUsed(c->slot) >= g_cySlotMax[c->slot]) { snprintf(why, sizeof why, "Your %s slot is full - remove one first", g_cySlotName[c->slot]); return why; }
    int cap = Cy_Capacity(), used = Cy_LoadUsed();
    bool over = used + c->load > cap;   /* (allowed - but too much chrome risks a Chrome Overload) */
    int caps = Cy_Caps();
    if (caps < Cy_Price(c)) { snprintf(why, sizeof why, "Not enough caps: %d needed, you have %d", Cy_Price(c), caps); return why; }
    Cy_CapsChange(-Cy_Price(c));
    CyInst *in = &g_cyInst[g_cyN]; memset(in, 0, sizeof *in);
    snprintf(in->id, sizeof in->id, "%s", c->id);
    {   /* (what you paid, kept in the id's spare bytes 21-22 - saves stay the same layout - so taking it out refunds exactly that) */
        uint16_t paid = (uint16_t)(Cy_Price(c) > 65535 ? 65535 : Cy_Price(c)); if (strlen(in->id) <= 20) memcpy(in->id + 21, &paid, 2); }
    for (int k = 0; k < CY_MAXMOD && c->mod[k].av; k++) {
        if (Cy_ModAV(c->mod[k].av, c->mod[k].amt)) { snprintf(in->m[in->n].av, sizeof in->m[0].av, "%s", c->mod[k].av); in->m[in->n].amt = c->mod[k].amt; in->n++; }
        else Log("Cyberware: %s - couldn't change %s (left out)", c->name, c->mod[k].av);
    }
    g_cyN++;
    Cy_Buzz(3500);
    Log("Cyberware: installed %s for %d caps (%d stat changes)", c->name, Cy_Price(c), in->n);
    if (over) snprintf(why, sizeof why, "%s installed - OVER CAPACITY (%d / %d): your hits can now set off a Chrome Overload", c->name, used + c->load, cap);
    else snprintf(why, sizeof why, "%s installed", c->name);
    {   /* Cyber Eyes take the left grip + trigger for the scan: a left-arm launcher or grapple can't fire with them */
        bool eyes = false, leftUse = false;
        for (int i = 0; i < g_cyN; i++) { const char *id = g_cyInst[i].id; const CyImpl *o = Cy_Find(id);
            if (o && o->special == CYS_EYES) eyes = true;
            if ((!strncmp(id, "arm_launch", 10) || !strncmp(id, "arm_grapple", 11)) && Cy_ArmSide(id) == 0) leftUse = true; }
        if (eyes && leftUse) { size_t l = strlen(why); snprintf(why + l, sizeof why - l, ". With Cyber Eyes a left-arm launcher or grapple can't fire - use the right arm"); }
    }
    return why;
}
static int Cy_Paid(const CyInst *in, const CyImpl *c)   /* what was paid for it (bought before 2.18.18: its price now) */
{
    uint16_t paid = 0; if (strlen(in->id) <= 20) memcpy(&paid, in->id + 21, 2);
    return paid ? (int)paid : Cy_Price(c);
}
static const char *Cy_Remove(const CyImpl *c)
{
    static char why[160];
    if (!Cy_CanInstallHere()) return "Only a ripperdoc can take implants out";
    int i = Cy_InstIdx(c->id); if (i < 0) return "Not installed";
    if (c->slot == CY_CORE && g_cyTempN) return "Wait for the ability to finish first";
    int refund = Cy_Paid(&g_cyInst[i], c);   /* (taking chrome out is free and gives back what you paid for it - 2.18.18) */
    for (int k = 0; k < g_cyInst[i].n; k++) Cy_ModAV(g_cyInst[i].m[k].av, -g_cyInst[i].m[k].amt);
    memmove(&g_cyInst[i], &g_cyInst[i + 1], sizeof(CyInst) * (size_t)(g_cyN - i - 1)); g_cyN--;
    Cy_CapsChange(refund);
    Cy_Buzz(2000);
    Log("Cyberware: removed %s (refund %d caps)", c->name, refund);
    snprintf(why, sizeof why, "%s removed - %d caps back", c->name, refund);
    return why;
}

/* ---- abilities ---- */
static double g_cyAbilEnd = 0, g_cyAbilReady = 0, g_cyHeartReady = 0; static int g_cyAbil = 0;
static bool g_cySlowSet = false;
static void Cy_TempMod(const char *av, int amt)
{
    if (g_cyTempN < 8 && Cy_ModAV(av, amt)) { snprintf(g_cyTemp[g_cyTempN].av, sizeof g_cyTemp[0].av, "%s", av); g_cyTemp[g_cyTempN].amt = amt; g_cyTempN++; }
}
static void Cy_TempEnd(void)
{
    for (int i = 0; i < g_cyTempN; i++) Cy_ModAV(g_cyTemp[i].av, -g_cyTemp[i].amt);
    g_cyTempN = 0;
}
static void Cy_CoStart(void)
{
    if (g_cyCO) return;
    g_cyCO = true; g_cyCOEnd = QpcMs() + 20000.0;
    static const CyMod boost[2] = { { "DamageResist", 50 }, { "SpeedMult", 50 } };   /* (+50 resistance, +50% movement speed) */
    for (int k = 0; k < 2; k++)
        if (g_cyCoTempN < 4 && Cy_ModAV(boost[k].av, boost[k].amt)) { snprintf(g_cyCoTemp[g_cyCoTempN].av, sizeof g_cyCoTemp[0].av, "%s", boost[k].av); g_cyCoTemp[g_cyCoTempN].amt = boost[k].amt; g_cyCoTempN++; }
    Cy_GsSet(0, 1.5f);
    UIMessage("CHROME OVERLOAD"); Cy_Buzz(3999);
    Log("Cyberware: Chrome Overload! (+50%% damage, +50 damage resistance, +50%% speed, kills heal 20%% and add 3 s, 20 s)");
}
static void Cy_CoEnd(bool undo)
{
    if (!g_cyCO) return;
    if (undo) for (int i = 0; i < g_cyCoTempN; i++) Cy_ModAV(g_cyCoTemp[i].av, -g_cyCoTemp[i].amt);
    g_cyCoTempN = 0; g_cyCO = false; g_cyCOReady = QpcMs() + 30000.0;
    Cy_GsSet(0, 1.0f);
    if (undo) { UIMessage("Chrome Overload wore off"); Log("Cyberware: Chrome Overload over"); }
}
/* xNVSE's events: a hit you land, a kill you make (counted here, handled on the next tick) */
static void *Cy_Form(void *scr);
static void *volatile g_cyShot[32]; static volatile LONG g_cyShotW = 0, g_cyShotR = 0;
static void *volatile g_cyJudasRef = NULL;   /* (Judas: his blade's hits burn and throw - 2.18.22) */
static void *volatile g_cyJHit[16]; static volatile LONG g_cyJHitW = 0, g_cyJHitR = 0;
static void Cy_OnHit(void *thisObj, void *params)
{
    (void)thisObj; void **p = (void **)params; void *pl = GetPlayer();
    if (p && p[0] && p[1] && p[1] == g_cyJudasRef && p[0] != p[1] && g_cyJHitW - g_cyJHitR < 16) { g_cyJHit[g_cyJHitW & 15] = p[0]; InterlockedIncrement(&g_cyJHitW); }
    if (p && pl && p[1] == pl && p[0] && p[0] != pl) {
        InterlockedIncrement(&g_cyHits);
        if (g_cyShotW - g_cyShotR < 32) { g_cyShot[g_cyShotW & 31] = p[0]; InterlockedIncrement(&g_cyShotW); }   /* (who you hit - for Hunter's Vector) */
        if (g_cyBaptism && g_cyFHitW - g_cyFHitR < 32) { g_cyFHit[g_cyFHitW & 31] = p[0]; InterlockedIncrement(&g_cyFHitW); }
    }
    else if (p && pl && p[1] && p[0] && p[1] != pl) Ce_Event(p[1], p[0], false);   /* (someone else's hit: a chromed enemy's?) */
}
/* everyone who dies is noted (handled on the next tick: a Fiend gets a Fiend Ear to loot - FNVVRMC - Hunter.esp) */
static void *volatile g_cyDead[32]; static volatile LONG g_cyDeadW = 0, g_cyDeadR = 0;
static void Cy_OnDeath(void *thisObj, void *params)
{
    (void)thisObj; void **p = (void **)params; void *pl = GetPlayer();
    if (p && p[0] && p[0] != pl && g_cyDeadW - g_cyDeadR < 32) { g_cyDead[g_cyDeadW & 31] = p[0]; InterlockedIncrement(&g_cyDeadW); }
    if (p && pl && p[1] == pl && p[0] && p[0] != pl) { InterlockedIncrement(&g_cyKills); InterlockedIncrement(&g_cyKillsL);
        if (g_cyPKillW - g_cyPKillR < 16) { g_cyPKill[g_cyPKillW & 15] = p[0]; InterlockedIncrement(&g_cyPKillW); } }
    else if (p && pl && p[1] && p[0] && p[1] != pl) Ce_Event(p[1], p[0], true);
}
static NVSEInterface *g_cyNvse = NULL;
static void Cyber_Events(void)
{
    static bool done = false; if (done || !g_cyNvse) return; done = true;
    NVSEInterface *nvse = g_cyNvse;
    NVSEEventManagerInterface *em = (NVSEEventManagerInterface *)nvse->QueryInterface(kInterface_EventManager);
    bool h = em && em->SetNativeEventHandler && em->SetNativeEventHandler("onhit", Cy_OnHit);
    bool d = em && em->SetNativeEventHandler && em->SetNativeEventHandler("ondeath", Cy_OnDeath);
    Log("Cyberware: hit events %s, kill events %s (Chrome Overload needs them)", h ? "on" : "NOT AVAILABLE", d ? "on" : "NOT AVAILABLE");
}
static void Cy_SlowTime(bool on)
{
    volatile float *target = (volatile float *)0x011AC3A4;   /* (the game eases its global time multiplier toward this - as VATS does) */
    if (IsBadWritePtr((void *)target, 4)) return;
    if (on) { *target = 0.35f; g_cySlowSet = true; }
    else if (g_cySlowSet) { *target = 1.0f; g_cySlowSet = false; }
}
static void Cy_AbilityStop(const char *why)
{
    if (!g_cyAbil) return;
    if (g_cyAbil == CYS_SLOWMO) Cy_SlowTime(false);
    Cy_TempEnd();
    Log("Cyberware: ability over (%s)", why);
    g_cyAbil = 0;
}
static void Cy_AbilityStart(void)
{
    const CyImpl *c = Cy_Core(); double now = QpcMs();
    if (!c) return;
    if (c->special == CYS_HACK) { Cy_HackOpen(); return; }
    if (g_cyAbil) { Cy_Buzz(400); return; }
    if (now < g_cyAbilReady) { char m[96]; snprintf(m, sizeof m, "%s recharging - %d s", c->name, (int)ceil((g_cyAbilReady - now) / 1000.0)); UIMessage(m); Cy_Buzz(400); return; }
    g_cyAbil = c->special;
    double dur = 8000, cool = 60000;
    switch (c->special) {
    case CYS_SLOWMO: Cy_SlowTime(true); dur = 8000; cool = 60000; break;
    case CYS_BERSERK: Cy_TempMod("DamageResist", 25); Cy_TempMod("MeleeDamage", 25); Cy_TempMod("UnarmedDamage", 25); dur = 12000; cool = 60000; break;
    case CYS_CAMO: Cy_TempMod("Chameleon", 1); dur = 12000; cool = 90000; break;
    default: g_cyAbil = 0; return;
    }
    if (g_cyBrainOk) dur += 4000.0;   /* (Cyber Brained: the ability lasts 4 s longer) */
    if (g_cyBrainOk) { double c0 = cool; cool -= 4000.0 * g_cyN; if (cool < 6000.0) cool = 6000.0;   /* (Cyber Brained: 4 s less per piece of chrome, 6 s at least) */
        Log("Cyber Brained: %d pieces of chrome - cooldown %.0f s instead of %.0f s", g_cyN, cool / 1000.0, c0 / 1000.0); }
    g_cyAbilEnd = now + dur; g_cyAbilReady = now + dur + cool;
    Cy_Buzz(3999);
    char m[96]; snprintf(m, sizeof m, "%s engaged", c->name); UIMessage(m);
    Log("Cyberware: %s engaged", c->name);
}
/* the two-squeeze gesture: both grips squeezed hard, let go, squeezed again - within 0.6 s */
static void Cy_Gesture(const VRControllerState_t *l, const VRControllerState_t *r, bool okL, bool okR)
{
    static int phase = 0; static double at = 0;
    if (!g_cyOn || !okL || !okR || !g_inGameplay || IsMenuMode() || g_pipOpen) { phase = 0; g_cyHackOpen = false; return; }
    {   /* jump (A) pressed: a second jump in the air with Kinetic Calves */
        static bool aPrev = false; bool a = Pressed(r, EVRButtonId_k_EButton_A);
        if (a && !aPrev && !g_cyDashGrip) g_cyJumpEdge = true;   /* (right grip + jump is the dash) */
        aPrev = a;
    }
    {   /* Cyber Eyes: left grip + left trigger held - scanning; the right stick (left/right) picks a quickhack, the right trigger uploads it */
        static bool centred = false, rtWas = false;
        bool scan = g_cyEyes && l->rAxis[2].x > 0.7f && l->rAxis[1].x > 0.6f;
        g_cyHackOpen = scan;
        float x = r->rAxis[0].x; bool rt = r->rAxis[1].x > 0.7f;
        if (scan) {
            if (fabsf(x) < 0.3f) centred = true;
            else if (centred && fabsf(x) > 0.7f) { centred = false; g_cyHackStep = x > 0 ? 1 : -1; }
            if (rt && !rtWas) g_cyHackFire = true;
        } else centred = false;
        rtWas = rt;
    }
    float gl = l->rAxis[2].x, gr = r->rAxis[2].x; double now = QpcMs();
    bool both = gl > 0.85f && gr > 0.85f, none = gl < 0.35f && gr < 0.35f;
    if (phase && now - at > 600.0) phase = 0;
    if (phase == 0 && both) { phase = 1; at = now; }
    else if (phase == 1 && none) phase = 2;
    else if (phase == 2 && both) { phase = 0; if (Cy_Core()) g_cyActivate = true; }
}
#include "fnvr_cyber_enemy.c"
/* ---- Cyber Eyes and Brain Dancer decks: scanning and quickhacks ----
   Cyber Eyes: hold the left grip and left trigger - everyone around is outlined (the game's Detect Life glow), and whoever
   your gun hand points at shows their health. With a Brain Dancer Deck too: the right stick (left / right) picks a
   quickhack and the right trigger uploads it to them (5 s each): Reboot Optics 3 RAM (they can't see you), Weapon Glitch 3
   (their weapon keeps failing), Cyberpsychosis 5 (frenzied: they attack whoever is nearest), Cyberware Malfunction 4 (their
   chrome shuts off), Rogue AI (all your RAM, only when full: a person or a robot dies outright). RAM refills 1 every 2 s
   (Mk.5: 5 a second). */
#define CY_HACK_MS 5000.0
static float g_cyRam = -1; static int g_cyHackSel = 0; static void *g_cyStunScr = NULL;
static struct { char *ref; uint32_t id; int kind, aggr; double until, next; } g_cyHk[16]; static int g_cyHkN = 0;
static int Cy_DeckTier(void) { const CyImpl *c = Cy_Core(); return c && c->special == CYS_HACK ? c->id[9] - '0' : 0; }
static int Cy_DeckRam(int t) { static const int r[6] = { 0, 5, 7, 10, 15, 20 }; return t >= 1 && t <= 5 ? r[t] : 0; }
static void Cy_HackOpen(void) { UIMessage(g_cyEyes ? "Quickhacks: hold the left grip + left trigger to scan, right trigger uploads" : "Quickhacks need Cyber Eyes (optics)"); }
static char *Cy_HackTarget(void)   /* the living character nearest the line your gun hand points along (within 8 degrees, 45 m) */
{
    int h = g_leftHanded ? 0 : 1; if (!g_handWOk[h]) return NULL;
    float f[3] = { -g_handWR[h][0][2], -g_handWR[h][1][2], -g_handWR[h][2][2] };
    char *best = NULL, *pl = (char *)GetPlayer(), *r = NULL; float bestA = cosf(8.0f * 3.14159265f / 180.0f); int guard = 0;
    while ((r = Ce_NextFoe(r)) != NULL && guard++ < 120) {
        if (r == pl || IsBadReadPtr(r, 0x40)) continue;
        const float *P = (const float *)(r + 0x30);
        float d[3] = { P[0] - g_handW[h][0], P[1] - g_handW[h][1], P[2] + 0.9f * g_unitsPerMeter - g_handW[h][2] };
        float L = V3Len(d); if (L < 1.0f || L > 45.0f * g_unitsPerMeter) continue;
        float c = (d[0] * f[0] + d[1] * f[1] + d[2] * f[2]) / L;
        if (c > bestA) { bestA = c; best = r; }
    }
    return best;
}
/* Rogue AI landing: a red shock runs over them, they lock up for a second - then it takes all their health (the kill is yours) */
static void Cy_RogueStart(char *ref)
{
    static void *sFx = NULL;
    if (!g_cyStunScr) g_cyStunScr = Cy_Compile("ref fnvrT\nint iOn\nBegin Function { fnvrT, iOn }\nfnvrT.SetRestrained iOn\nEnd\n");
    if (!sFx) sFx = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.PlayMagicShaderVisuals LaserCritGlowFXShader 1.2\nfnvrT.PlayMagicShaderVisuals DLC03TeslaFXShader 1.2\nEnd\n");
    uint32_t id = *(uint32_t *)(ref + 0x0C); double now = QpcMs();
    int i; for (i = 0; i < g_cyHkN; i++) if (g_cyHk[i].id == id && g_cyHk[i].kind == 6) return;   /* (already on its way) */
    if (g_cyHkN >= 16) { g_cyHkN--; }   /* (the list full: the oldest goes - this one matters more) */
    i = g_cyHkN++; g_cyHk[i].ref = ref; g_cyHk[i].id = id; g_cyHk[i].kind = 6; g_cyHk[i].until = now + 1000.0; g_cyHk[i].next = g_cyHk[i].until;
    Ce_Call(sFx, ref, 1, 0, NULL);
    Ce_Call(g_cyStunScr, ref, 2, 1, NULL);
}
/* Cyberware Malfunction on a cyber dog (Rex, Roxie, the cyberdogs): its implants lock up - it can't move for the 5 s */
static void Cy_DogMalfunction(char *ref, uint32_t id, double now)
{
    if (!g_cyStunScr) g_cyStunScr = Cy_Compile("ref fnvrT\nint iOn\nBegin Function { fnvrT, iOn }\nfnvrT.SetRestrained iOn\nEnd\n");
    int i; for (i = 0; i < g_cyHkN; i++) if (g_cyHk[i].id == id && g_cyHk[i].kind == 5) break;
    if (i == g_cyHkN) { if (g_cyHkN >= 16) return; g_cyHk[i].ref = ref; g_cyHk[i].id = id; g_cyHk[i].kind = 5; g_cyHkN++; }
    g_cyHk[i].until = now + CY_HACK_MS; g_cyHk[i].next = now;
    Log("Cyberware Malfunction: cyber dog %s (%08X) locked up for 5 s", Cy_RefName(ref), id);
}
static void Cy_Note(const char *m) { if (g_gameOk) QueueUIMessage(m, 0, NULL, NULL, 1.0f, false); }   /* (a short one: the scan overlay keeps them coming) */
static void Cy_HackTick(void)
{
    double now = QpcMs(); static double last = 0;
    g_cyEyes = g_cyOn && Cy_Has(CYS_EYES);
    int t = Cy_DeckTier(), cap = Cy_DeckRam(t);
    if (!t) g_cyRam = -1;
    else {   /* RAM refills */
        if (g_cyRam < 0) g_cyRam = (float)cap;
        float dt = last > 0 ? (float)((now - last) / 1000.0) : 0; if (dt > 0.5f) dt = 0.5f;
        g_cyRam += dt * (t == 5 ? 5.0f : 0.5f); if (g_cyRam > cap) g_cyRam = (float)cap;
    }
    last = now;
    static void *sBlind, *sSeeAgain, *sStop, *sDisarm, *sKill, *sKind, *sNearest, *sGlow, *sGlowOff; static bool tried = false;
    if (!tried && (t || g_cyEyes || g_cyHkN)) { tried = true;
        sBlind = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.ModAV Perception -10\nfnvrT.StopCombat\nEnd\n");
        sSeeAgain = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.ModAV Perception 10\nEnd\n");
        sStop = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nif fnvrT.IsInCombat\nfnvrT.StopCombat\nendif\nEnd\n");
        sDisarm = Cy_Compile("ref fnvrT\nref rFnvrWho\nBegin Function { fnvrT }\nset rFnvrWho to fnvrT.GetEquippedObject 5\nif rFnvrWho\nfnvrT.UnequipItem rFnvrWho 0 1\nendif\nEnd\n");
        sKill = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.Kill player\nEnd\n");
        sKind = Cy_Compile("ref fnvrT\nint fnviV\nBegin Function { fnvrT }\nset fnviV to fnvrT.GetCreatureType\nSetFunctionValue fnviV\nEnd\n");
        sNearest = Cy_Compile("ref rFnvrWho\nref fnvrT\nref rBest\nfloat fnvfD\nfloat fBest\nBegin Function { rFnvrWho }\nset fBest to 3000\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != rFnvrWho\nif fnvrT != player\nif fnvrT.GetDead == 0\nset fnvfD to rFnvrWho.GetDistance fnvrT\nif fnvfD < fBest\nset fBest to fnvfD\nset rBest to fnvrT\nendif\nendif\nendif\nendif\nset fnvrT to GetNextRef\nloop\nif rBest\nrFnvrWho.StartCombat rBest\nendif\nEnd\n");
        /* (the scan: everyone alive within 45 m glows for a moment - renewed while you hold it) */
        sGlow = Cy_Compile("ref fnvrT\nBegin Function { }\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != player\nif fnvrT.GetDead == 0\nif player.GetDistance fnvrT < 3150\nfnvrT.PlayMagicShaderVisuals LifeDetected 1.5\nendif\nendif\nendif\nset fnvrT to GetNextRef\nloop\nEnd\n");
        sGlowOff = Cy_Compile("ref fnvrT\nBegin Function { }\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != player\nfnvrT.StopMagicShaderVisuals LifeDetected\nendif\nset fnvrT to GetNextRef\nloop\nEnd\n");
        Log("Cyber Eyes / Brain Dancer: scan %s, quickhacks %s", sGlow ? "ready" : "FAILED", sBlind && sDisarm && sKill && sNearest ? "ready" : "partly FAILED");
    }
    /* Hunter's Vector (FNVVRMC - Hunter.esp): every hit on a person or robot has a 2% chance to upload a quickhack picked at
       random - Reboot Optics, Weapon Glitch, Cyberpsychosis, Cyberware Malfunction or Rogue AI. No RAM, no deck needed. */
    while (g_cyShotR != g_cyShotW) {
        char *r = (char *)g_cyShot[g_cyShotR & 31]; InterlockedIncrement(&g_cyShotR);
        static void *vec = NULL; static bool vTried = false;
        if (!vTried) { vTried = true; vec = Cy_Form(Cy_Compile("ref rFnvrForm\nBegin Function { }\nset rFnvrForm to FNVVRMCHunterVector\nSetFunctionValue rFnvrForm\nEnd\n"));
            Log("Hunter's Vector: %s", vec ? "found - its hits can upload quickhacks" : "not loaded (FNVVRMC - Hunter.esp)"); }
        if (!vec || !(PlayerWeaponForm() == vec || (g_lg.on && g_lg.base == vec)) || !r || IsBadReadPtr(r, 0x40)) continue;   /* (in either hand) */
        if (rand() % 100 >= 2) continue;
        uint32_t id = *(uint32_t *)(r + 0x0C);
        if (LookupForm(id) != (void *)r || Ce_Num(2, r) > 0.5) continue;
        bool dog = Ce_IsCyberDog(r);
        if (*(BYTE *)(r + 0x04) == 0x3C && !dog) {   /* (creatures: robots and cyber dogs only) */
            static void *sK = NULL; if (!sK) sK = Cy_Compile("ref fnvrT\nint fnviV\nBegin Function { fnvrT }\nset fnviV to fnvrT.GetCreatureType\nSetFunctionValue fnviV\nEnd\n");
            double kd = -1; Ce_Call(sK, r, 1, 0, &kd); if ((int)kd != 6) continue;
        }
        static const char *const vn[5] = { "Reboot Optics", "Weapon Glitch", "Cyberpsychosis", "Cyberware Malfunction", "Rogue AI" };
        int k = rand() % 5;
        if (k == 1 && dog) k = 0;   /* (a dog has no weapon to glitch) */
        if (k == 3 && dog) { Cy_DogMalfunction(r, id, now); k = -1; }   /* (a cyber dog's implants lock up: it drops for the 5 s) */
        else if (k == 3 && !Ce_ChromeOff(r, now + CY_HACK_MS)) k = rand() % 3;   /* (no chrome in them to shut off: one of the others) */
        if (k < 0) { char m[128]; snprintf(m, sizeof m, "Hunter's Vector: Cyberware Malfunction uploaded - %s", Cy_RefName(r)); UIMessage(m); continue; }
        if (!tried) {   /* (the quickhack scripts, if nothing else has needed them yet) */
            tried = true;
            sBlind = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.ModAV Perception -10\nfnvrT.StopCombat\nEnd\n");
            sSeeAgain = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.ModAV Perception 10\nEnd\n");
            sStop = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nif fnvrT.IsInCombat\nfnvrT.StopCombat\nendif\nEnd\n");
            sDisarm = Cy_Compile("ref fnvrT\nref rFnvrWho\nBegin Function { fnvrT }\nset rFnvrWho to fnvrT.GetEquippedObject 5\nif rFnvrWho\nfnvrT.UnequipItem rFnvrWho 0 1\nendif\nEnd\n");
            sKill = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.Kill player\nEnd\n");
            sKind = Cy_Compile("ref fnvrT\nint fnviV\nBegin Function { fnvrT }\nset fnviV to fnvrT.GetCreatureType\nSetFunctionValue fnviV\nEnd\n");
            sNearest = Cy_Compile("ref rFnvrWho\nref fnvrT\nref rBest\nfloat fnvfD\nfloat fBest\nBegin Function { rFnvrWho }\nset fBest to 3000\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != rFnvrWho\nif fnvrT != player\nif fnvrT.GetDead == 0\nset fnvfD to rFnvrWho.GetDistance fnvrT\nif fnvfD < fBest\nset fBest to fnvfD\nset rBest to fnvrT\nendif\nendif\nendif\nendif\nset fnvrT to GetNextRef\nloop\nif rBest\nrFnvrWho.StartCombat rBest\nendif\nEnd\n");
            sGlow = Cy_Compile("ref fnvrT\nBegin Function { }\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != player\nif fnvrT.GetDead == 0\nif player.GetDistance fnvrT < 3150\nfnvrT.PlayMagicShaderVisuals LifeDetected 1.5\nendif\nendif\nendif\nset fnvrT to GetNextRef\nloop\nEnd\n");
            sGlowOff = Cy_Compile("ref fnvrT\nBegin Function { }\nset fnvrT to GetFirstRef 200 1\nwhile fnvrT != 0\nif fnvrT != player\nfnvrT.StopMagicShaderVisuals LifeDetected\nendif\nset fnvrT to GetNextRef\nloop\nEnd\n");
        }
        if (k == 4) Cy_RogueStart(r);
        else if (k != 3) {
            int i; for (i = 0; i < g_cyHkN; i++) if (g_cyHk[i].id == id && g_cyHk[i].kind == k) break;
            if (i == g_cyHkN) {
                if (g_cyHkN >= 16) continue;
                g_cyHk[i].ref = r; g_cyHk[i].id = id; g_cyHk[i].kind = k; g_cyHkN++;
                if (k == 0) Ce_Call(sBlind, r, 1, 0, NULL);
                if (k == 2) { int a = (int)Ce_Num(3, r); g_cyHk[i].aggr = a >= 0 && a <= 3 ? a : 1; Ce_SetAggr(r, 3); Ce_Call(sStop, r, 1, 0, NULL); }
            }
            g_cyHk[i].until = now + CY_HACK_MS; g_cyHk[i].next = now;
        }
        char m[128]; snprintf(m, sizeof m, "Hunter's Vector: %s uploaded - %s", vn[k], Cy_RefName(r)); UIMessage(m);
        Log("Hunter's Vector: %s on %s (%08X)", vn[k], Cy_RefName(r), id);
    }
    /* the hacks running on people */
    for (int i = 0; i < g_cyHkN; ) {
        char *r = g_cyHk[i].ref; bool live = LookupForm(g_cyHk[i].id) == (void *)r && Ce_Num(2, r) < 0.5;
        if (!live || now >= g_cyHk[i].until) {
            if (live && g_cyHk[i].kind == 6) { Ce_Call(g_cyStunScr, r, 2, 0, NULL); Ce_Call(sKill, r, 1, 0, NULL); Log("Rogue AI: %s (%08X) - all their health gone", Cy_RefName(r), g_cyHk[i].id); }
            if (live) { if (g_cyHk[i].kind == 5) Ce_Call(g_cyStunScr, r, 2, 0, NULL); if (g_cyHk[i].kind == 0) Ce_Call(sSeeAgain, r, 1, 0, NULL); if (g_cyHk[i].kind == 2) { Ce_SetAggr(r, g_cyHk[i].aggr); Ce_Call(sStop, r, 1, 0, NULL); } }
            g_cyHk[i] = g_cyHk[--g_cyHkN]; continue;
        }
        if (now >= g_cyHk[i].next) {
            if (g_cyHk[i].kind == 0) { Ce_Call(sStop, r, 1, 0, NULL); g_cyHk[i].next = now + 1000.0; }   /* (blind: they keep losing you) */
            else if (g_cyHk[i].kind == 1) { Ce_Call(sDisarm, r, 1, 0, NULL); g_cyHk[i].next = now + 500.0; }   /* (their weapon keeps glitching out) */
            else if (g_cyHk[i].kind == 2) { Ce_Call(sNearest, r, 1, 0, NULL); g_cyHk[i].next = now + 2000.0; }   /* (a new victim now and then) */
            else if (g_cyHk[i].kind == 5) { Ce_Call(g_cyStunScr, r, 2, 1, NULL); g_cyHk[i].next = g_cyHk[i].until; }   /* (Quickie: stunned) */
            else g_cyHk[i].next = g_cyHk[i].until;
        }
        i++;
    }
    /* scanning */
    static bool scanWas = false; static double glowAt = 0, infoAt = 0, tgtAt = 0; static char *tgt = NULL; static uint32_t tgtId = 0, shownId = 0; static int shownSel = -1;
    bool scan = g_cyHackOpen && g_cyEyes;
    if (!scan) {
        if (scanWas && sGlowOff && g_scriptIntf && g_scriptIntf->CallFunctionAlt) g_scriptIntf->CallFunctionAlt(sGlowOff, GetPlayer(), 0);
        scanWas = false; g_cyHackFire = false; g_cyHackStep = 0; tgt = NULL; shownId = 0; shownSel = -1; return;
    }
    if (!scanWas) { scanWas = true; glowAt = 0; Cy_Buzz(800); }
    if (now >= glowAt && sGlow && g_scriptIntf->CallFunctionAlt) { glowAt = now + 1000.0; g_scriptIntf->CallFunctionAlt(sGlow, GetPlayer(), 0); }
    if (now >= tgtAt) { tgtAt = now + 400.0; tgt = Cy_HackTarget(); tgtId = tgt ? *(uint32_t *)(tgt + 0x0C) : 0; }
    if (tgt && LookupForm(tgtId) != (void *)tgt) { tgt = NULL; tgtId = 0; }
    static const char *const nm[5] = { "Reboot Optics", "Weapon Glitch", "Cyberpsychosis", "Cyberware Malfunction", "Rogue AI" };
    int cost[5] = { 3, 3, 5, 4, cap };
    if (g_cyHackStep) { g_cyHackSel = (g_cyHackSel + g_cyHackStep + 5) % 5; g_cyHackStep = 0; }
    if (tgtId != shownId || g_cyHackSel != shownSel || now >= infoAt) {   /* the overlay text: who, their health, your RAM and the hack picked */
        infoAt = now + 1000.0; shownId = tgtId; shownSel = g_cyHackSel;
        char m[200], who[96] = "no target";
        if (tgt) snprintf(who, sizeof who, "%s  HP %.0f%%", Cy_RefName(tgt), Ce_Num(0, tgt) * 100.0);
        if (t) snprintf(m, sizeof m, "%s  |  RAM %d/%d  |  < %s (%d) >", who, (int)g_cyRam, cap, nm[g_cyHackSel], cost[g_cyHackSel]);
        else snprintf(m, sizeof m, "%s", who);
        Cy_Note(m);
    }
    if (!g_cyHackFire) return;
    g_cyHackFire = false;
    if (!t) return;   /* (Cyber Eyes alone: just the scan) */
    int k = g_cyHackSel;
    if (!tgt) { Cy_Note("Quickhack: no one there - point your gun hand at them"); Cy_Buzz(300); return; }
    if (k == 4 && g_cyRam < cap - 0.01f) { char m[96]; snprintf(m, sizeof m, "Rogue AI needs a full deck - RAM %d/%d", (int)g_cyRam, cap); Cy_Note(m); Cy_Buzz(300); return; }
    if (g_cyRam < cost[k] - 0.01f) { char m[96]; snprintf(m, sizeof m, "Not enough RAM for %s (%d) - %d/%d", nm[k], cost[k], (int)g_cyRam, cap); Cy_Note(m); Cy_Buzz(300); return; }
    char *r = tgt; uint32_t id = tgtId;
    bool ok = true;
    bool dog = Ce_IsCyberDog(r);
    if (*(BYTE *)(r + 0x04) == 0x3C && !dog) {   /* (creatures: only robots and cyber dogs can be hacked) */
        double kd = -1; Ce_Call(sKind, r, 1, 0, &kd);
        if ((int)kd != 6) { Cy_Note("Quickhacks only work on people, robots and cyber dogs"); Cy_Buzz(300); return; }
    }
    if (k == 1 && dog) { Cy_Note("Weapon Glitch: a cyber dog has no weapon"); Cy_Buzz(300); return; }
    if (k == 3 && dog) Cy_DogMalfunction(r, id, now);   /* (its implants lock up: it drops for the 5 s) */
    else if (k == 3) ok = Ce_ChromeOff(r, now + CY_HACK_MS);
    if (!ok) { Cy_Note("No cyberware in them to shut off"); Cy_Buzz(300); return; }
    if (k == 4) Cy_RogueStart(r);
    else if (k != 3) {   /* (one hack of each kind per person: a new one starts it over) */
        int i; for (i = 0; i < g_cyHkN; i++) if (g_cyHk[i].id == id && g_cyHk[i].kind == k) break;
        if (i == g_cyHkN) {
            if (g_cyHkN >= 16) { Cy_Note("Quickhack: too many hacks running"); return; }
            g_cyHk[i].ref = r; g_cyHk[i].id = id; g_cyHk[i].kind = k; g_cyHkN++;
            if (k == 0) Ce_Call(sBlind, r, 1, 0, NULL);
            if (k == 2) { int a = (int)Ce_Num(3, r); g_cyHk[i].aggr = a >= 0 && a <= 3 ? a : 1; Ce_SetAggr(r, 3); Ce_Call(sStop, r, 1, 0, NULL); }
        }
        g_cyHk[i].until = now + CY_HACK_MS; g_cyHk[i].next = now;
    }
    g_cyRam -= (float)cost[k];
    char m[128]; snprintf(m, sizeof m, "%s uploaded: %s - RAM %d/%d", nm[k], Cy_RefName(r), (int)g_cyRam, cap); UIMessage(m);
    Cy_Buzz(3999); shownId = 0;
    Log("Brain Dancer: %s on %s (%08X), %d RAM left of %d", nm[k], Cy_RefName(r), id, (int)g_cyRam, cap);
}
/* Quickie (legendary mantis blade): its 30% proc - Cyberware Malfunction for 5 s (chromed or not, the jolt lands), shocked, stunned 1 s */
static void Cy_QuickieProc(char *ref, uint32_t id)
{
    double now = QpcMs();
    if (!g_cyStunScr) g_cyStunScr = Cy_Compile("ref fnvrT\nint iOn\nBegin Function { fnvrT, iOn }\nfnvrT.SetRestrained iOn\nEnd\n");
    bool chrome = Ce_ChromeOff(ref, now + CY_HACK_MS);
    int i; for (i = 0; i < g_cyHkN; i++) if (g_cyHk[i].id == id && g_cyHk[i].kind == 5) break;
    if (i == g_cyHkN && g_cyHkN < 16) { g_cyHk[i].ref = ref; g_cyHk[i].id = id; g_cyHk[i].kind = 5; g_cyHkN++; }
    if (i < 16) { g_cyHk[i].until = now + 1000.0; g_cyHk[i].next = now; }
    char m[96]; snprintf(m, sizeof m, "Quickie: %s %s", Cy_RefName(ref), chrome ? "- cyberware offline" : "jolted"); UIMessage(m);
    Log("Quickie: %08X - %s, shocked, stunned 1 s", id, chrome ? "Cyberware Malfunction" : "no chrome to shut off");
}
/* ---- arm weapons: skills, the effects they put on what they hit, the arm launcher ---- */
static int g_cySkExpl = 0, g_cySkMelee = 0, g_cySkUnarmed = 0, g_cyCrit = 0; static bool g_cyBarrageOk = false;
/* ---- Praying Mantis (perk: a mantis blade, Agility 10, Endurance 10) ----
   every blade hit adds a bleed stack (no limit) and sets the one it hit bleeding (10 s, renewed by each hit). While anyone is
   bleeding: each stack heals you 5% of your health a second (20 stacks: 100%/s), and every bleeding enemy loses 1% of their
   health a second per stack (20 stacks: 20%/s). When the last bleed ends (dead or run out) the stacks reset. */
static bool g_cyMantisOk = false;
static int g_cyMantisStacks = 0;
static struct { char *ref; uint32_t id; double until; } g_cyMantis[32]; static int g_cyMantisN = 0;
static void Cy_MantisHit(char *ref, uint32_t id)
{
    double now = QpcMs(); int i;
    for (i = 0; i < g_cyMantisN; i++) if (g_cyMantis[i].id == id && g_cyMantis[i].ref == ref) break;
    if (i == g_cyMantisN) { if (g_cyMantisN >= 32) return; g_cyMantis[g_cyMantisN].ref = ref; g_cyMantis[g_cyMantisN].id = id; g_cyMantisN++; }
    g_cyMantis[i].until = now + 10000.0;
    g_cyMantisStacks++;
    if (g_cyMantisStacks == 1 || g_cyMantisStacks % 5 == 0) { char m[80]; snprintf(m, sizeof m, "Praying Mantis x%d", g_cyMantisStacks); UIMessage(m); }
    static int l = 0; if (l++ < 40) Log("Praying Mantis: %08X bleeding - %d stacks", id, g_cyMantisStacks);
}
static void Cy_MantisTick(void)
{
    static double next = 0; double now = QpcMs();
    if (!g_cyMantisN) { if (g_cyMantisStacks) { Log("Praying Mantis: every bleed is over - %d stacks reset", g_cyMantisStacks); g_cyMantisStacks = 0; } return; }
    if (now < next) return; next = now + 250.0;   /* (four ticks a second, a quarter of the per-second amounts each) */
    static void *dmg = NULL, *heal = NULL; static bool bad = false;
    if (!dmg && !bad) {
        dmg = Cy_Compile("ref rWho\nint fnviP\nfloat fnvfM\nfloat fnvfD\nfloat fHP\nBegin Function { rWho, fnviP }\nset fHP to rWho.GetAV Health\nif fHP > 0\n"
                         "set fnvfM to rWho.GetBaseAV Health\nset fnvfD to fnvfM * fnviP / 10000\nif fnvfD >= fHP\nrWho.Kill player\nset fHP to 0\nelse\nrWho.DamageAV Health fnvfD\nset fHP to fHP - fnvfD\nendif\nendif\nSetFunctionValue fHP\nEnd\n");
        heal = Cy_Compile("int fnviP\nfloat fnvfM\nBegin Function { fnviP }\nset fnvfM to player.GetBaseAV Health\nset fnvfM to fnvfM * fnviP / 10000\nplayer.RestoreAV Health fnvfM\nEnd\n");
        bad = !dmg || !heal; if (bad) Log("Praying Mantis: couldn't set up its scripts");
    }
    if (bad) { g_cyMantisN = 0; return; }
    int pDmg = g_cyMantisStacks * 100 / 4, pHeal = g_cyMantisStacks * 500 / 4;   /* (hundredths of a percent per tick) */
    typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
    CallFn_t call = (CallFn_t)g_scriptIntf->CallFunction; if (!call || !GetPlayer()) return;
    for (int i = 0; i < g_cyMantisN; ) {
        bool live = now < g_cyMantis[i].until && LookupForm(g_cyMantis[i].id) == (void *)g_cyMantis[i].ref;
        if (live) {
            struct { double num; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
            live = call(dmg, GetPlayer(), NULL, &res, 2, g_cyMantis[i].ref, pDmg) && res.type == 1 && res.num > 0;
        }
        if (!live) { g_cyMantis[i] = g_cyMantis[--g_cyMantisN]; continue; }
        i++;
    }
    if (g_cyMantisN) { struct { double num; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res); call(heal, GetPlayer(), NULL, &res, 1, pHeal); }
}
static void Cy_SkillsTick(void)
{
    static double at = 0; if (QpcMs() < at) return; at = QpcMs() + 2000.0;
    static void *scr = NULL; static bool bad = false;
    if (!scr && !bad) { scr = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetAV Explosives * 1000000 + player.GetAV MeleeWeapons * 1000 + player.GetAV Unarmed\nSetFunctionValue fnviV\nEnd\n"); bad = !scr; }
    double v = 0; if (!scr || !Cy_CallNum(scr, 0, 0, &v) || v < 0) return;
    long long n = (long long)(v + 0.5); g_cySkExpl = (int)(n / 1000000); g_cySkMelee = (int)(n / 1000 % 1000); g_cySkUnarmed = (int)(n % 1000);
    static void *se = NULL; static bool sbad = false;   /* (Strength, Agility, Endurance: Cyber Gorilla needs STR 10 + END 10, Praying Mantis AGI 10 + END 10) */
    if (!se && !sbad) { se = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetAV Strength * 10000 + player.GetAV Agility * 100 + player.GetAV Endurance\nSetFunctionValue fnviV\nEnd\n"); sbad = !se; }
    static int en = 0; double w = 0; if (se && Cy_CallNum(se, 0, 0, &w) && w >= 0) {
        int n2 = (int)(w + 0.5), st = n2 / 10000, ag = n2 / 100 % 100; en = n2 % 100;
        bool ok = st >= 10 && en >= 10;
        if (ok != g_cyGorillaOk && g_cyMechArms) UIMessage(ok ? "Cyber Gorilla: active" : "Cyber Gorilla needs Strength 10 and Endurance 10");
        g_cyGorillaOk = ok;
        bool blades = g_cyArmKindH[0] == 1 || g_cyArmKindH[1] == 1;
        bool mk = ag >= 10 && en >= 10;
        if (mk != g_cyMantisOk && blades) UIMessage(mk ? "Praying Mantis: active" : "Praying Mantis needs Agility 10 and Endurance 10");
        g_cyMantisOk = mk; }
    static void *sl = NULL; static bool lbad = false;   /* (Luck and crit chance: Missile Barrage) */
    if (!sl && !lbad) { sl = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetAV Luck * 1000 + player.GetAV CritChance\nSetFunctionValue fnviV\nEnd\n"); lbad = !sl; }
    double u = 0; if (sl && Cy_CallNum(sl, 0, 0, &u) && u >= 0) {
        int n3 = (int)(u + 0.5); g_cyCrit = n3 % 1000;
        bool bo = n3 / 1000 >= 10 && en >= 10;
        bool launcher = g_cyLaunchH[0] >= 0 || g_cyLaunchH[1] >= 0;
        if (bo != g_cyBarrageOk && launcher) UIMessage(bo ? "Missile Barrage: active - 5 rockets" : "Missile Barrage needs Luck 10 and Endurance 10");
        g_cyBarrageOk = bo; }
    static void *si = NULL; static bool ibad = false;   /* (Intelligence: Cyber Brained) */
    if (!si && !ibad) { si = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.GetAV Intelligence\nSetFunctionValue fnviV\nEnd\n"); ibad = !si; }
    double q = 0; if (si && Cy_CallNum(si, 0, 0, &q)) {
        bool br = q >= 9.5 && en >= 10;
        if (br != g_cyBrainOk && g_cyN > 0) UIMessage(br ? "Cyber Brained: active" : "Cyber Brained needs Intelligence 10 and Endurance 10");
        g_cyBrainOk = br; }
}
/* (from the hit code) the extra damage this hand's arm weapon adds to a blow: blades x(1 + Melee Weapons/100), Mech Arms
   x(1 + Unarmed/100) - double at 100 - and its effect queued to go on whoever was hit */
static float Cy_ArmBlow(int h, char *ref, uint32_t id)
{
    if (h < 0 || h > 1 || g_cyArmKindH[h] == 0) return 0;   /* (an arm weapon on this hand - a pair adds its damage through Unarmed Damage, so its own bonus is 0: before 2.18.18 a pair's effects never happened) */
    float sk = g_cyArmKindH[h] == 2 ? (float)g_cySkUnarmed : (float)g_cySkMelee; if (sk > 100) sk = 100; if (sk < 0) sk = 0;
    if (g_cyArmKindH[h] == 1 && g_cyMantisOk && ref) Cy_MantisHit(ref, id);   /* (Praying Mantis: a blade hit is a bleed stack) */
    if (g_cyThunderH[h] && ref && rand() % 100 < 20 && g_cyFxN < 16) { g_cyFxQ[g_cyFxN].ref = ref; g_cyFxQ[g_cyFxN].id = id; g_cyFxQ[g_cyFxN].fx = 6; g_cyFxN++; }   /* (Thunder Cannon: discharge) */
    if (g_cyQuickieH[h] && ref && rand() % 100 < 30 && g_cyFxN < 16) { g_cyFxQ[g_cyFxN].ref = ref; g_cyFxQ[g_cyFxN].id = id; g_cyFxQ[g_cyFxN].fx = 5; g_cyFxN++; }   /* (Quickie: the daemon goes in) */
    if (g_cyArmFxH[h] && ref && g_cyFxN < 16) { g_cyFxQ[g_cyFxN].ref = ref; g_cyFxQ[g_cyFxN].id = id; g_cyFxQ[g_cyFxN].fx = g_cyArmFxH[h]; g_cyFxN++; }
    if (g_cyArmFxH[h] == 1 && g_cyArmKindH[h] == 1 && ref && !Cy_FireHot() && rand() % 100 < 30 && g_cyFxN < 16) {   /* (thermal blades: 30% a hit to set them properly on fire) */
        g_cyFxQ[g_cyFxN].ref = ref; g_cyFxQ[g_cyFxN].id = id; g_cyFxQ[g_cyFxN].fx = 7; g_cyFxN++; }
    float dmg = g_cyArmDmg[h] * (1.0f + sk / 100.0f);
    if (g_cyArmFxH[h] == 1 && g_cyBaptism && ref) {   /* Baptism by Fire: a thermal arm's blow is fire damage */
        dmg *= Cy_FireMult();
        g_cyFireDealt += dmg + 20.0f;   /* (the blow and the burn it sets: 4 a second for 5 s) */
        if (Cy_FireHot() && g_cyFxN < 16) { g_cyFxQ[g_cyFxN].ref = ref; g_cyFxQ[g_cyFxN].id = id; g_cyFxQ[g_cyFxN].fx = 7; g_cyFxN++; }   /* (set on fire, every time) */
    }
    return dmg;
}
static void Cy_FxFlush(void)
{
    static void *scr = NULL; static bool bad = false;
    if (g_cyFxN && !scr && !bad) {
        scr = Cy_Compile("ref rWho\nint fnviK\nBegin Function { rWho, fnviK }\nif fnviK == 1\nrWho.CastImmediateOnSelf FNVVRMCEnchThermal\nelseif fnviK == 2\nrWho.CastImmediateOnSelf FNVVRMCEnchElectric\n"
                         "elseif fnviK == 3\nrWho.CastImmediateOnSelf FNVVRMCEnchToxic\nelseif fnviK == 4\nrWho.CastImmediateOnSelf FNVVRMCEnchBleed\nelseif fnviK == 7\nrWho.CastImmediateOnSelf EnchIncendiaryGrenadeEffect\nendif\nEnd\n");
        bad = !scr; if (bad) Log("Cyberware: arm weapon effects need FNVVRMC - Cyberware.esp");
    }
    for (int i = 0; i < g_cyFxN; i++)
        if (scr && LookupForm(g_cyFxQ[i].id) == (void *)g_cyFxQ[i].ref && g_scriptIntf->CallFunctionAlt) {
            if (g_cyFxQ[i].fx == 6) {   /* Thunder Cannon: 100 electric damage to them and every enemy within 6 m (not your companions) */
                static void *th = NULL; static bool thBad = false;
                if (!th && !thBad) { th = Cy_Compile("ref fnvrT\nref rFnvrWho\nfloat fnvfH\nint fnviN\nBegin Function { fnvrT }\nset fnviN to 0\nset rFnvrWho to GetFirstRef 200 1\nwhile rFnvrWho != 0\nif rFnvrWho != player\nif rFnvrWho.GetDead == 0\nif rFnvrWho.GetDistance fnvrT < 420\n"
                    "if rFnvrWho == fnvrT || rFnvrWho.GetPlayerTeammate == 0\nset fnvfH to rFnvrWho.GetAV Health\nif fnvfH <= 100\nrFnvrWho.Kill player\nelse\nrFnvrWho.DamageAV Health 100\nendif\nrFnvrWho.CastImmediateOnSelf FNVVRMCEnchElectric\nrFnvrWho.PlayMagicShaderVisuals PulseDisableFXShader 1\nset fnviN to fnviN + 1\nendif\nendif\nendif\nendif\nset rFnvrWho to GetNextRef\nloop\nSetFunctionValue fnviN\nEnd\n");   /* (a while loop, like the other scripts here - a GoTo out of an if block can upset the game's if-tracking) */
                    thBad = !th; if (thBad) Log("Thunder Cannon: couldn't set up its discharge"); }
                double n = 0; if (th) Ce_Call(th, g_cyFxQ[i].ref, 1, 0, &n);
                char m[80]; snprintf(m, sizeof m, "THUNDER CANNON - %d hit", (int)n); UIMessage(m); Cy_Buzz(3999);
                Log("Thunder Cannon: discharge from %08X - %d hit for 100", g_cyFxQ[i].id, (int)n);
                continue;
            }
            if (g_cyFxQ[i].fx == 5) { Cy_QuickieProc(g_cyFxQ[i].ref, g_cyFxQ[i].id); g_scriptIntf->CallFunctionAlt(scr, GetPlayer(), 2, g_cyFxQ[i].ref, 2); continue; }
            g_scriptIntf->CallFunctionAlt(scr, GetPlayer(), 2, g_cyFxQ[i].ref, g_cyFxQ[i].fx);
            static int l = 0; static const char *const nm[] = { "", "burning", "shocked", "poisoned", "bleeding", "", "", "set on fire" };
            if (l++ < 20 && g_cyFxQ[i].fx >= 0 && g_cyFxQ[i].fx <= 7) Log("Cyberware: %08X %s (arm weapon)", g_cyFxQ[i].id, nm[g_cyFxQ[i].fx]);
        }
    g_cyFxN = 0;
}
/* the arm launcher: make a fist with that hand (grip) and pull the trigger - a mini-rocket out of the forearm. 3 rockets;
   empty, it refills itself in 20 s (5 s at Explosives 100, in between in step); 70 explosive damage x(1 + Explosives/100). */
static struct { int rounds; double refillAt; bool trigWas, gripWas, gripFirst; } g_cyLn[2] = { { 3, 0, false, false, false }, { 3, 0, false, false, false } };
static void *Cy_Form(void *scr)
{
    typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
    if (!scr || !g_scriptIntf || !g_scriptIntf->CallFunction || !GetPlayer()) return NULL;
    struct { union { double num; void *form; } v; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
    if (!((CallFn_t)g_scriptIntf->CallFunction)(scr, GetPlayer(), NULL, &res, 0) || res.type != 2) return NULL;
    return res.v.form;
}
/* Jack's Favorite's 0.05%: Rogue AI into whoever the beam is aimed at (within 4 degrees, 60 m) - a person or robot dies */
static void Cy_JackRogue(const float *o, const float *f)
{
    char *best = NULL, *pl = (char *)GetPlayer(), *r = NULL; float bestA = cosf(4.0f * 3.14159265f / 180.0f); int guard = 0;
    while ((r = Ce_NextFoe(r)) != NULL && guard++ < 120) {
        if (r == pl || IsBadReadPtr(r, 0x40)) continue;
        const float *P = (const float *)(r + 0x30);
        float d[3] = { P[0] - o[0], P[1] - o[1], P[2] + 0.9f * g_unitsPerMeter - o[2] };
        float L = V3Len(d); if (L < 1.0f || L > 60.0f * g_unitsPerMeter) continue;
        float c = (d[0] * f[0] + d[1] * f[1] + d[2] * f[2]) / L;
        if (c > bestA) { bestA = c; best = r; }
    }
    if (!best) return;
    static void *sK = NULL, *sKind = NULL;
    if (!sK) sK = Cy_Compile("ref fnvrT\nBegin Function { fnvrT }\nfnvrT.Kill player\nEnd\n");
    if (!sKind) sKind = Cy_Compile("ref fnvrT\nint fnviV\nBegin Function { fnvrT }\nset fnviV to fnvrT.GetCreatureType\nSetFunctionValue fnviV\nEnd\n");
    if (*(BYTE *)(best + 0x04) == 0x3C && !Ce_IsCyberDog(best)) { double kd = -1; Ce_Call(sKind, best, 1, 0, &kd); if ((int)kd != 6) return; }   /* (people, robots and cyber dogs only) */
    (void)sK; Cy_RogueStart(best);
    char m[96]; snprintf(m, sizeof m, "Jack's Favorite: ROGUE AI uploaded - %s", Cy_RefName(best)); UIMessage(m); Cy_Buzz(3999);
    Log("Jack's Favorite: Rogue AI on %s (%08X)", Cy_RefName(best), *(uint32_t *)(best + 0x0C));
}
static struct { char *ref; uint32_t id; double until; } g_cyRkt[16];
static void Cy_LaunchTick(void)
{
    static const char *const kn[6] = { "Frag", "Thermal", "Electric", "Toxic", "Shrapnel", "Jack" };
    static void *proj[6], *expl[6], *launcherW, *laserW; static int dmgOff[6]; static bool tried = false, ok = false;
    static struct { double fireLeft, reloadAt, nextShot, last; bool init; } jk[2];   /* (Jack's Favorite: seconds of beam left, recharge) */
    double now = QpcMs();
    float sk = (float)(g_cySkExpl > 100 ? 100 : g_cySkExpl < 0 ? 0 : g_cySkExpl);
    double refillMs = g_cyBrainOk ? 3000.0 : (20.0 - 15.0 * sk / 100.0) * 1000.0;   /* (Cyber Brained: 3 s) */
    int cap = g_cyBarrageOk ? 5 : 3;   /* (Missile Barrage: 5 rockets) */
    static bool capWas = false; static int lastH = -1; static double lastShot = 0;
    if (g_cyBarrageOk != capWas) { capWas = g_cyBarrageOk;   /* (perk on: a full launcher tops up to 5; off: down to 3) */
        for (int h = 0; h < 2; h++) { if (g_cyBarrageOk && g_cyLn[h].rounds == 3 && !g_cyLn[h].refillAt) g_cyLn[h].rounds = 5; if (g_cyLn[h].rounds > cap) g_cyLn[h].rounds = cap; } }
    {   /* Missile Barrage: a kill soon after a rocket - your crit chance to get 1 rocket back (over 50%: a 50% chance of 2) */
        LONG k = InterlockedExchange(&g_cyKillsL, 0);
        if (k && g_cyBarrageOk && lastH >= 0 && g_cyLaunchH[lastH] >= 0 && now - lastShot < 4000.0)
            for (LONG i = 0; i < k; i++) {
                int ch = g_cyCrit > 50 ? 50 : g_cyCrit, n = g_cyCrit > 50 ? 2 : 1;
                if (rand() % 100 >= ch) continue;
                int r0 = g_cyLn[lastH].rounds; g_cyLn[lastH].rounds = r0 + n > cap ? cap : r0 + n;
                if (g_cyLn[lastH].rounds >= cap) g_cyLn[lastH].refillAt = 0;
                char m[64]; snprintf(m, sizeof m, "Missile Barrage: +%d rocket%s", g_cyLn[lastH].rounds - r0, g_cyLn[lastH].rounds - r0 == 1 ? "" : "s"); if (g_cyLn[lastH].rounds > r0) UIMessage(m);
                Log("Missile Barrage: a rocket kill (crit %d%%) - %d -> %d rockets", g_cyCrit, r0, g_cyLn[lastH].rounds);
            }
    }
    if (g_cyLaunchH[0] >= 0 || g_cyLaunchH[1] >= 0) {
    if (!tried) {
        tried = true; char src[160]; ok = true;
        for (int k = 0; k < 6; k++) {
            snprintf(src, sizeof src, "ref rFnvrForm\nBegin Function { }\nset rFnvrForm to FNVVRMCArmRocket%s\nSetFunctionValue rFnvrForm\nEnd\n", kn[k]); void *s1 = Cy_Compile(src);
            snprintf(src, sizeof src, "ref rFnvrForm\nBegin Function { }\nset rFnvrForm to FNVVRMCArmRocketExplosion%s\nSetFunctionValue rFnvrForm\nEnd\n", kn[k]); void *s2 = Cy_Compile(src);
            proj[k] = Cy_Form(s1); expl[k] = Cy_Form(s2); dmgOff[k] = -1;
            if (expl[k]) for (int o = 0x18; o < 0x100; o += 4) if (!IsBadReadPtr((char *)expl[k] + o, 4) && *(float *)((char *)expl[k] + o) == 70.0f) { dmgOff[k] = o; break; }
            if ((!proj[k] || !expl[k]) && k < 5) ok = false;
            Log("Cyberware: arm launcher %s rocket %s, explosion damage %s", kn[k], proj[k] ? "found" : "MISSING", dmgOff[k] >= 0 ? "found" : "not found (fixed 70)");
        }
        launcherW = LookupForm(0x00004340);   /* (WeapMissileLauncher: the rockets count as an explosive weapon of yours) */
        laserW = LookupForm(0x0009073B);      /* (WeapNVLaserRCW: Jack's Favorite's bolts) */
        g_cyLaunchWeap = launcherW; g_cyLaserWeap = laserW;
        if (!ok) UIMessage("The arm launcher needs FNVVRMC - Cyberware.esp");
    }
    }
    for (int h = 0; h < 2; h++) {
        if (g_cyLaunchH[h] < 0 || (h == 0 && g_cyEyes)) { g_cyLn[h].trigWas = false; jk[h].init = false; continue; }   /* (Cyber Eyes: the left grip + trigger is the scan) */
        if (g_cyLn[h].refillAt > 0 && now >= g_cyLn[h].refillAt) {
            g_cyLn[h].rounds = cap; g_cyLn[h].refillAt = 0;
            if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 1500);
            Log("Cyberware: %s arm launcher refilled - %d rockets", h ? "right" : "left", cap);
        }
        if (g_gripHeld[h] && !g_cyLn[h].gripWas) g_cyLn[h].gripFirst = g_grapTrigH[h] < 0.35f;   /* (fist first, then trigger - a trigger pulled first stays bullet time) */
        if (!g_gripHeld[h]) g_cyLn[h].gripFirst = false;
        g_cyLn[h].gripWas = g_gripHeld[h];
        bool pull = g_gripHeld[h] && g_cyLn[h].gripFirst && g_grapTrigH[h] > 0.7f && g_handWOk[h] && !g_holding[h] && !g_pipOpen;
        int ah = g_leftHanded ? 0 : 1;
        if (h == ah && g_weaponOutThisFrame && PlayerWeaponType() > 2) pull = false;   /* (the gun hand with a gun out: its trigger fires the gun) */
        bool edge = pull && !g_cyLn[h].trigWas; g_cyLn[h].trigWas = pull;
        if (g_cyLaunchH[h] == 5) {   /* Jack's Favorite: a held beam - 20 bolts a second, 6 s of fire, then a 6 s recharge (Cyber Brained: 3 s) */
            if (!jk[h].init) { jk[h].init = true; jk[h].fireLeft = 6000.0; jk[h].reloadAt = 0; jk[h].last = now; }
            double dt = now - jk[h].last; jk[h].last = now; if (dt > 100.0) dt = 100.0;
            if (jk[h].reloadAt > 0 && now >= jk[h].reloadAt) { jk[h].reloadAt = 0; jk[h].fireLeft = 6000.0; if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 1500); Log("Jack's Favorite: recharged"); }
            if (!pull) { jk[h].nextShot = 0; continue; }
            if (jk[h].reloadAt > 0) { if (edge) { char m[80]; snprintf(m, sizeof m, "Jack's Favorite recharging (%.0f s)", (jk[h].reloadAt - now) / 1000.0); UIMessage(m); } continue; }
            if (!ok || !proj[5] || !expl[5] || !o_ProjSpawn || !laserW) { if (edge) UIMessage("Jack's Favorite needs the newest FNVVRMC - Cyberware.esp"); continue; }
            jk[h].fireLeft -= dt;
            if (jk[h].nextShot < now - 100.0) jk[h].nextShot = now;
            int shots = 0;
            while (now >= jk[h].nextShot && shots < 3) {
                jk[h].nextShot += 50.0; shots++; g_cyFireAt = now;   /* (burning bolts: fire, for Baptism by Fire) */
                float d[3]; bool fd = now - g_foreDirAt[h] < 150.0 && V3Len(g_foreDirW[h]) > 0.5f;
                for (int i = 0; i < 3; i++) d[i] = fd ? g_foreDirW[h][i] : -g_handWR[h][i][2];
                float dl = V3Len(d); if (dl < 0.5f) break; for (int i = 0; i < 3; i++) d[i] /= dl;
                float pos[3]; for (int i = 0; i < 3; i++) pos[i] = g_handW[h][i] + d[i] * 12.0f + g_handWR[h][i][1] * 2.0f;
                char *player = (char *)GetPlayer(); void *cell = *(void **)(player + 0x40);
                float hh = atan2f(d[0], d[1]), pp = -asinf(fminf(fmaxf(d[2], -1.0f), 1.0f));
                void *r = o_ProjSpawn(proj[5], player, NULL, laserW, pos[0], pos[1], pos[2], hh, pp, NULL, NULL, 0, 0, 0.0f, 0.0f, (uint32_t)(uintptr_t)cell);
                if (r) { int fo[4]; int nfo = BT_DirOffsets((char *)r, hh, pp, fo); BT_Add((char *)r, hh, pp, fo, nfo);
            *(float *)((char *)r + 0x3C) = 0.25f;   /* (a quarter of the missile's size - 2.18.17) */
            for (int q = 0; q < 16; q++) if (!g_cyRkt[q].ref || now > g_cyRkt[q].until) { g_cyRkt[q].ref = (char *)r; g_cyRkt[q].id = *(uint32_t *)((char *)r + 0x0C); g_cyRkt[q].until = now + 12000.0; break; } }
                if (rand() % 10000 < 5) Cy_JackRogue(pos, d);   /* (0.05%: Rogue AI) */
            }
            if (shots && g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 900);
            if (jk[h].fireLeft <= 0) {
                jk[h].reloadAt = now + (g_cyBrainOk ? 3000.0 : 6000.0); jk[h].nextShot = 0;
                UIMessage("Jack's Favorite overheated - recharging"); Log("Jack's Favorite: 6 s of fire spent - recharging");
            }
            continue;
        }
        if (!edge) continue;
        if (g_cyLn[h].rounds <= 0) {
            if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 300);
            char m[80]; snprintf(m, sizeof m, "Arm launcher refilling (%.0f s)", g_cyLn[h].refillAt > now ? (g_cyLn[h].refillAt - now) / 1000.0 : 0.0); UIMessage(m);
            continue;
        }
        int k = g_cyLaunchH[h];
        if (!ok || !proj[k] || !o_ProjSpawn) continue;
        float dmg = 70.0f * (1.0f + sk / 100.0f);
        if (dmgOff[k] >= 0) *(float *)((char *)expl[k] + dmgOff[k]) = dmg;
        float d[3]; bool fd = now - g_foreDirAt[h] < 150.0 && V3Len(g_foreDirW[h]) > 0.5f;
        for (int i = 0; i < 3; i++) d[i] = fd ? g_foreDirW[h][i] : -g_handWR[h][i][2];
        float dl = V3Len(d); if (dl < 0.5f) continue; for (int i = 0; i < 3; i++) d[i] /= dl;
        float pos[3]; for (int i = 0; i < 3; i++) pos[i] = g_handW[h][i] + d[i] * 12.0f + g_handWR[h][i][1] * 2.0f;
        char *player = (char *)GetPlayer(); void *cell = *(void **)(player + 0x40);
        float hh = atan2f(d[0], d[1]), pp = -asinf(fminf(fmaxf(d[2], -1.0f), 1.0f));
        void *r = o_ProjSpawn(proj[k], player, NULL, launcherW, pos[0], pos[1], pos[2], hh, pp, NULL, NULL, 0, 0, 0.0f, 0.0f, (uint32_t)(uintptr_t)cell);
        if (r) { int fo[4]; int nfo = BT_DirOffsets((char *)r, hh, pp, fo); BT_Add((char *)r, hh, pp, fo, nfo); }
        g_cyLn[h].rounds--; lastH = h; lastShot = now;
        if (k == 1) g_cyFireAt = now;   /* (an incendiary rocket: its hits are fire, for Baptism by Fire) */
        if (g_cyLn[h].rounds <= 0 && !g_cyLn[h].refillAt) g_cyLn[h].refillAt = now + refillMs;
        if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 3999);
        Log("Cyberware: %s arm launcher - %s rocket (%.0f damage), %d left%s", h ? "right" : "left", kn[k], dmg, g_cyLn[h].rounds,
            g_cyLn[h].rounds <= 0 ? " - refilling" : "");
    }
}
/* the arm launcher's rockets drawn at a quarter size: their model can come a frame or two after they're made, so it's kept small */
static void Cy_RocketScaleTick(double now)
{
    for (int q = 0; q < 16; q++) {
        char *r = g_cyRkt[q].ref; if (!r) continue;
        if (now > g_cyRkt[q].until || LookupForm(g_cyRkt[q].id) != (void *)r) { g_cyRkt[q].ref = NULL; continue; }
        *(float *)(r + 0x3C) = 0.25f;
        char *rs = *(char **)(r + 0x64); char *root = rs && !IsBadReadPtr(rs, 0x18) ? *(char **)(rs + 0x14) : NULL;
        if (root && MR_Ok(root)) *(float *)(root + NIAV_LOCAL_SCALE) = 0.25f;
    }
}
/* Dash Actuators: right grip held + jump - a burst the way the left stick points (20 AP): on the ground or once in each jump,
   and the speed carries on through the air (2.18.16: a real push through the momentum system - the old one stepped you 5 feet
   by moving you and stopped at anything it touched, so it barely moved you). Dash, jump, double jump, dash again. */
static void Cy_DashTick(void)
{
    static double nextOk = 0; static bool airUsed = false;
    char *player = (char *)GetPlayer(); if (!player) return;
    double now = QpcMs();
    char *proc = *(char **)(player + 0x68);
    char *ctrl = (proc && *(uint8_t *)(proc + 0x28) <= 1) ? *(char **)(proc + 0x138) : NULL;
    bool inAir = ctrl && !IsBadReadPtr(ctrl + 0x548, 4) && *(float *)(ctrl + 0x548) > 0.08f;
    if (!inAir && now > g_momAirHoldUntil) airUsed = false;
    if (!g_cyDashReq) return;
    g_cyDashReq = false;
    if (!Cy_Has(CYS_DASH) || g_climbing || Grapple_Busy() || now < nextOk) return;
    if (inAir && airUsed) { Cy_Buzz(200); return; }   /* (one air dash a jump - land, or double jump first) */
    static void *apScr = NULL; static bool bad = false;
    if (!apScr && !bad) { apScr = Cy_Compile("int iOk\nBegin Function { }\nset iOk to 0\nif player.GetAV ActionPoints >= 20\nplayer.DamageAV ActionPoints 20\nset iOk to 1\nendif\nSetFunctionValue iOk\nEnd\n"); bad = !apScr; }
    double ok = 0;
    if (!apScr || !Cy_CallNum(apScr, 0, 0, &ok) || ok < 0.5) { UIMessage("Not enough Action Points to dash (20)"); Cy_Buzz(300); return; }
    float hd = *PlayerRotZ(player), sx = g_cyDashStick[0], sy = g_cyDashStick[1];
    if (sx * sx + sy * sy < 0.04f) { sx = 0; sy = 1; }   /* (stick at rest: straight ahead) */
    float fw[2] = { sinf(hd), cosf(hd) }, rt[2] = { cosf(hd), -sinf(hd) };
    float dir[2] = { fw[0] * sy + rt[0] * sx, fw[1] * sy + rt[1] * sx };
    float u = g_unitsPerMeter;
    Mom_Burst(dir, 20.0f * u, 170.0, 10.0f * u, NULL, 0);   /* (about 3.4 m in the burst, then 10 m/s carried on) */
    if (inAir) airUsed = true;
    nextOk = now + 350.0;
    Cy_Buzz(3999);
    static int ln = 0; if (ln++ < 10) Log("Cyberware: dash%s (stick %.2f %.2f)", inAir ? " in the air" : "", sx, sy);
}
/* the chrome lunge: arm chrome (blades or a Mech Arm) and anything in the legs - a hard swing forward launches you at the enemy
   you're facing, up to 15 yards away, and stops you just short so the hit lands (1 s between lunges) */
static void Cy_LungeTick(double now)
{
    static double nextOk = 0;
    if (now < nextOk || !g_inGameplay || g_climbing || Grapple_Busy() || g_pipOpen || g_setOpen || IsMenuMode() || g_momBurst.on) return;
    if (Cy_SlotUsed(CY_LEGS) <= 0 || PlayerWeaponType() > 0) return;   /* (chrome arms fight with fists up or nothing drawn) */
    int h = -1;
    for (int k = 0; k < 2; k++) if (g_cyArmKindH[k] != 0 && g_handWOk[k] && g_handSpeed[k] > 3.5f && (h < 0 || g_handSpeed[k] > g_handSpeed[h])) h = k;
    if (h < 0) return;
    char *pl = (char *)GetPlayer(); if (!pl) return;
    float hd = *PlayerRotZ(pl), fw[2] = { sinf(hd), cosf(hd) };
    const float *v = g_mechHandV[h]; float vh = sqrtf(v[0] * v[0] + v[1] * v[1]);
    if (vh < 1.0f || (v[0] * fw[0] + v[1] * fw[1]) < 0.55f * vh) return;   /* (the swing has to go forward) */
    nextOk = now + 300.0;   /* (no target: look again shortly, not every frame) */
    const float *P = (const float *)(pl + 0x30); float u = g_unitsPerMeter;
    char *best = NULL; float bestScore = 1e9f, bestD = 0;
    char *r = NULL; int guard = 0;
    while ((r = Ce_NextFoe(r)) != NULL && guard++ < 80) {
        if (r == pl || IsBadReadPtr(r, 0x40)) continue;
        const float *T = (const float *)(r + 0x30);
        float d[2] = { T[0] - P[0], T[1] - P[1] }, dl = sqrtf(d[0] * d[0] + d[1] * d[1]);
        if (dl < 1.8f * u || dl > 13.7f * u || fabsf(T[2] - P[2]) > 2.5f * u) continue;
        float c = (d[0] * fw[0] + d[1] * fw[1]) / dl; if (c < 0.87f) continue;   /* (within about 30 degrees of where you face) */
        if (Ce_Num(5, r) > 0.5) continue;   /* (never your companions) */
        if (Ce_Num(4, r) < 0.5 && Ce_Num(3, r) < 1.5) continue;   /* (someone fighting, or who'd attack you - not bystanders) */
        float sc = dl * (2.0f - c); if (sc < bestScore) { bestScore = sc; best = r; bestD = dl; }
    }
    if (!best) return;
    float dir[2] = { ((const float *)(best + 0x30))[0] - P[0], ((const float *)(best + 0x30))[1] - P[1] };
    float sp = 24.0f * u;
    Mom_Burst(dir, sp, bestD / sp * 1000.0 + 250.0, 3.0f * u, best, 1.1f * u);
    nextOk = now + 1000.0;
    if (g_vrSystem && g_handIdx[h] < FNVR_MAXDEV) g_vrSystem->TriggerHapticPulse(g_handIdx[h], 0, 3999);
    static int ln = 0; if (ln++ < 20) Log("Cyberware: lunge at %s %.1f m away (%s hand swing %.1f m/s)", Cy_RefName(best), bestD / u, h ? "right" : "left", g_handSpeed[h]);
}
static bool g_cyTalkHunter = false;
static bool g_cyFromDoc;
/* does any text in this piece of the interface (or below it) contain needle */
static bool Cy_TileHasText(char *t, const char *needle, int depth, int *budget)
{
    if (!Rd(t, 0x30) || depth > 16 || --(*budget) < 0) return false;
    char **vals = *(char ***)(t + 0x14); uint32_t nv = *(uint32_t *)(t + 0x18);
    if (vals && nv < 4096 && Rd(vals, nv * 4))
        for (uint32_t i = 0; i < nv; i++) {
            char *v = vals[i];
            if (!Rd(v, 0x14) || *(uint32_t *)v != 0xFC4 /* string */) continue;
            const char *s = *(const char **)(v + 0x0C);
            if (Rd(s, 1) && !IsBadStringPtrA(s, 1024) && strstr(s, needle)) return true;
        }
    char *node = *(char **)(t + 0x04);
    for (int k = 0; node && k < 300 && Rd(node, 12); k++, node = *(char **)node)
        if (Cy_TileHasText(*(char **)(node + 8), needle, depth + 1, budget)) return true;
    return false;
}
/* (diagnostics) the texts on the dialogue screen while talking to Hunter, logged once per line he says */
static void Cy_TileTexts(char *t, int depth, int *budget, char *out, size_t cap)
{
    if (!Rd(t, 0x30) || depth > 16 || --(*budget) < 0) return;
    char **vals = *(char ***)(t + 0x14); uint32_t nv = *(uint32_t *)(t + 0x18);
    if (vals && nv < 4096 && Rd(vals, nv * 4))
        for (uint32_t i = 0; i < nv; i++) {
            char *v = vals[i];
            if (!Rd(v, 0x14) || *(uint32_t *)v != 0xFC4) continue;
            const char *s = *(const char **)(v + 0x0C);
            if (!Rd(s, 1) || IsBadStringPtrA(s, 1024) || strlen(s) < 12) continue;
            size_t l = strlen(out); if (l + 70 < cap) snprintf(out + l, cap - l, "%s\"%.60s\"", l ? ", " : "", s);
        }
    char *node = *(char **)(t + 0x04);
    for (int k = 0; node && k < 300 && Rd(node, 12); k++, node = *(char **)node) Cy_TileTexts(*(char **)(node + 8), depth + 1, budget, out, cap);
}
/* is the Cyberware add-on in the load order? (once, at the first moment in game - the load order can't change after that) */
static void Cy_AddonCheck(void)
{
    static bool done = false; if (done || !g_inGameplay || !GetPlayer()) return;
    done = true;
    void *scr = Cy_Compile("int fnvi\nBegin Function { }\nset fnvi to IsModLoaded \"FNVVRMC - Cyberware.esp\"\nSetFunctionValue fnvi\nEnd\n");
    double v = -1;
    if (scr && Cy_CallNum(scr, 0, 0, &v) && v >= 0) g_cyAddon = v > 0.5;
    else {   /* (the check couldn't run: is the file there and listed?) */
        char dir[MAX_PATH], f[MAX_PATH]; GetModuleFileNameA(NULL, dir, MAX_PATH); DirOf(dir);
        snprintf(f, sizeof f, "%sData\\FNVVRMC - Cyberware.esp", dir);
        g_cyAddon = GetFileAttributesA(f) != INVALID_FILE_ATTRIBUTES;
    }
    g_cyOn = g_cyOnIni && g_cyAddon;
    Log("Cyberware add-on (FNVVRMC - Cyberware.esp): %s - cyberware %s", g_cyAddon ? "loaded" : "not loaded", g_cyOn ? "ON" : "off");
}
/* ---- Hunter as your companion (FNVVRMC - Hunter.esp) ----
   Bring him 50 Legion ears: his answer sets FNVVRMCHunterMate to 3 - here the 50 ears go to him, he becomes your teammate
   (his follow package runs while it's 1) and you get his perk, Second Heart. "Head back to the clinic" sets 2 (he walks
   home, the perk goes), "Let's get back to work" 1 again. If he dies the perk goes too. */
static int g_cyMate = 0;
static void Hm_Fail(const char *what) { static int n = 0; if (n++ < 20) Log("Hunter companion: the game wouldn't %s", what); }
static void Cy_HunterMateTick(double now)
{
    /* (2.18.17: one small script per job, each logged if the game refuses or fails it - the one big script did nothing at all
       in the game, silently, so Hunter never joined) */
    static double next = 0; static bool bad = false;
    static void *sGet, *sSet, *sEars, *sDead, *sIsTeam, *sTeam, *sHas, *sAdd, *sDel;
    if (bad || now < next) return;
    if (((const volatile bool *)0x011F308F)[1009] || IsMenuMode()) return;   /* (2.18.35: never mid-conversation or in a menu - scripts changing his
       teammate state and the globals his topics test, run every second while you talked to him, are the likely freeze) */
    next = now + 1000.0;
    if (!sGet) {
        sGet = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to FNVVRMCHunterMate\nSetFunctionValue fnviV\nEnd\n");
        if (!sGet) { bad = true; Log("Hunter companion: not available (FNVVRMC - Hunter.esp 2.18.5 or newer isn't loaded)"); return; }
        sSet = Cy_Compile("int fnviV\nBegin Function { fnviV }\nset FNVVRMCHunterMate to fnviV\nSetFunctionValue 1\nEnd\n");
        sEars = Cy_Compile("Begin Function { }\nplayer.RemoveItem LegionEar 50\nSetFunctionValue 1\nEnd\n");
        sDead = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to FNVVRMCHunterREF.GetDead\nSetFunctionValue fnviV\nEnd\n");
        sIsTeam = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to FNVVRMCHunterREF.GetPlayerTeammate\nSetFunctionValue fnviV\nEnd\n");
        sTeam = Cy_Compile("int fnviV\nBegin Function { fnviV }\nFNVVRMCHunterREF.SetPlayerTeammate fnviV\nFNVVRMCHunterREF.EvaluatePackage\nSetFunctionValue 1\nEnd\n");
        sHas = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.HasPerk FNVVRMCPerkSecondHeart\nSetFunctionValue fnviV\nEnd\n");
        sAdd = Cy_Compile("Begin Function { }\nplayer.AddPerk FNVVRMCPerkSecondHeart\nSetFunctionValue 1\nEnd\n");
        sDel = Cy_Compile("Begin Function { }\nplayer.RemovePerk FNVVRMCPerkSecondHeart\nSetFunctionValue 1\nEnd\n");
        Log("Hunter companion: ready (scripts %d%d%d%d%d%d%d%d%d)", !!sGet, !!sSet, !!sEars, !!sDead, !!sIsTeam, !!sTeam, !!sHas, !!sAdd, !!sDel);
    }
    {   /* (2.18.27) Hunter's health: 1690 */
        static int hg = -1; static void *sH = NULL; static bool hb = false;
        if (hg != g_cyGen) { hg = g_cyGen;
            if (!sH && !hb) { sH = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to 0\nif FNVVRMCHunterREF.GetBaseAV Health != 1690\nFNVVRMCHunterREF.SetAV Health 1690\nset fnviV to 1\nendif\nSetFunctionValue fnviV\nEnd\n"); hb = !sH; if (hb) Log("Hunter companion: the game wouldn't take his health script"); }
            double hv = 0; if (sH && Cy_CallNum(sH, 0, 0, &hv)) Log("Hunter companion: Hunter's health is 1690%s", hv > 0.5 ? " (set now)" : ""); } }
    {   /* (2.18.29) Ulysses travelling with you (the All Companions mod makes him a companion): Hunter's "Found Ulysses" talk */
        static void *sU = NULL; static bool ub = false; static int uWas = -1;
        if (!sU && !ub) { sU = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to 0\nif NVDLC04UlyssesREF.GetDead == 0\nif NVDLC04UlyssesREF.GetPlayerTeammate\nset fnviV to 1\nendif\nendif\n"
                                          "if FNVVRMCUlyssesTeam != fnviV\nset FNVVRMCUlyssesTeam to fnviV\nendif\nSetFunctionValue fnviV\nEnd\n"); ub = !sU; if (ub) Log("Hunter companion: no Ulysses check (Lonesome Road or Hunter.esp 2.18.29 missing)"); }
        double uv = 0; if (sU && Cy_CallNum(sU, 0, 0, &uv) && (int)uv != uWas) { uWas = (int)uv; Log("Hunter companion: Ulysses %s", uv > 0.5 ? "is travelling with you" : "isn't with you"); } }
    #define HM_RUN(scr, n, a, out, what) (scr && Cy_CallNum(scr, n, a, out) ? true : (Hm_Fail(what), false))
    double v = 0;
    if (!HM_RUN(sGet, 0, 0, &v, "read FNVVRMCHunterMate")) return;
    int mate = (int)v; bool joined = false;
    if (mate == 3 || mate == 4) {   /* he just said yes: 3 = for 50 Legion ears, 4 = Caesar's already dead (no ears) */
        if (mate == 3) HM_RUN(sEars, 0, 0, NULL, "take the 50 Legion ears");
        HM_RUN(sSet, 1, 1, NULL, "set FNVVRMCHunterMate to 1");
        mate = 1; joined = true;
    }
    double dead = 0; HM_RUN(sDead, 0, 0, &dead, "check if Hunter is dead");
    if (dead > 0.5) mate = 0;
    double team = 0, has = 0; HM_RUN(sIsTeam, 0, 0, &team, "check Hunter's teammate status"); HM_RUN(sHas, 0, 0, &has, "check the Second Heart perk");
    if (mate == 1) {
        if (team < 0.5 && HM_RUN(sTeam, 1, 1, NULL, "make Hunter your teammate")) Log("Hunter companion: Hunter is your teammate now - following you");
        if (has < 0.5) HM_RUN(sAdd, 0, 0, NULL, "give the Second Heart perk");
    } else {
        if (team > 0.5) HM_RUN(sTeam, 1, 0, NULL, "let Hunter go");
        if (has > 0.5) HM_RUN(sDel, 0, 0, NULL, "take the Second Heart perk");
    }
    #undef HM_RUN
    int r = (joined ? 10 : 0) + (mate == 1 ? 100 : 0) + mate;
    if (joined) { UIMessage("Hunter has joined you - Second Heart"); Cy_Buzz(2500); Log("Hunter companion: Hunter joined you (%s) - Second Heart", (int)v == 3 ? "50 Legion ears" : "Caesar already dead"); }
    else if (mate != g_cyMate) Log("Hunter companion: %s", mate == 1 ? "with you" : mate == 2 ? "waiting at the clinic" : "not with you");
    if (mate != g_cyMate && g_cyMate == 1 && mate == 2) UIMessage("Hunter is heading back to the clinic");
    g_cyMate = mate; g_cyHeart2 = r >= 100;
    /* the first time you reach the Fort (Fortification Hill's camp) with him: he has something to say about Caesar */
    static void *f = NULL; static bool fBad = false, fDone = false;
    static int fGen = -1; if (fGen != g_cyGen) { fGen = g_cyGen; fDone = false; }   /* (another game: its own Fort visit) */
    bool menu = ((const volatile bool *)0x011F308F)[1009] || ((const volatile bool *)0x011F308F)[1056];
    if (mate == 1 && !fBad && !fDone && !menu && g_inGameplay) {
        if (!f) { f = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to 0\nif FNVVRMCHunterFortSaid\nset fnviV to 2\n"
                "elseif player.GetDistance TheFortMapMarker < 3000\nif FNVVRMCHunterREF.GetDistance player < 2000\nif FNVVRMCHunterREF.IsInCombat == 0\n"
                "set FNVVRMCHunterFortSaid to 1\nFNVVRMCHunterREF.StartConversation player FNVVRMCHunterTopicFort\nset fnviV to 1\nendif\nendif\nendif\n"
                "SetFunctionValue fnviV\nEnd\n");
            if (!f) { fBad = true; Log("Hunter companion: no Fort conversation (FNVVRMC - Hunter.esp 2.18.6 or newer isn't loaded)"); } }
        double fv = 0;
        if (f && Cy_CallNum(f, 0, 0, &fv)) {
            if (fv > 1.5) fDone = true;
            else if (fv > 0.5) { fDone = true; Log("Hunter companion: you made it to the Fort - he has a word about Caesar"); }
        }
    }
}
/* Ripper on the Hill (FNVVRMC - Hunter.esp): asking Hunter at the Fort about the Legion's ripperdoc starts it; Judas, in the Fort's
   Weather Monitoring Station, talks first when you walk in; a fight when the talk goes wrong, or after he names Ulysses (Hunter
   speaks up first); done when Judas dies or you take the supply report off him. The dialogue sets the globals, this runs the quest and the fights. */
/* Judas's gladius: every hit sets them on fire and throws them (you: knocked back through the momentum system) */
static void Cy_JudasHits(void)
{
    static void *sF = NULL; static bool bad = false; static double nextFor[16]; static void *whoFor[16];
    while (g_cyJHitR != g_cyJHitW) {
        char *v = (char *)g_cyJHit[g_cyJHitR & 15]; InterlockedIncrement(&g_cyJHitR);
        char *j = (char *)g_cyJudasRef; if (!v || !j || IsBadReadPtr(v, 0x40) || IsBadReadPtr(j, 0x40)) continue;
        double now = QpcMs(); int slot = -1;   /* (one throw per victim per 0.6 s - a swing can register more than once) */
        for (int i = 0; i < 16; i++) if (whoFor[i] == v) slot = i;
        if (slot < 0) { slot = 0; for (int i = 1; i < 16; i++) if (nextFor[i] < nextFor[slot]) slot = i; whoFor[slot] = v; nextFor[slot] = 0; }
        if (now < nextFor[slot]) continue; nextFor[slot] = now + 600.0;
        if (!sF && !bad) {
            sF = Cy_Compile("ref rFnvrV\nBegin Function { rFnvrV }\nrFnvrV.CastImmediateOnSelf EnchIncendiaryGrenadeEffect\nif rFnvrV != player\nFNVVRMCJudasREF.PushActorAway rFnvrV 14\nendif\nSetFunctionValue 1\nEnd\n");
            bad = !sF; if (bad) Log("Ripper on the Hill: the game wouldn't take Judas's blade script");
        }
        typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
        struct { double num; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
        if (sF && g_scriptIntf && g_scriptIntf->CallFunction) ((CallFn_t)g_scriptIntf->CallFunction)(sF, GetPlayer(), NULL, &res, 1, v);
        {   /* his thermal mantis blades with Praying Mantis (AGI 10, END 10): every hit a bleed on them, a stack that heals him (up to 10, 5 s) */
            static int stacks = 0; static double stackUntil = 0; static void *sB = NULL; static bool bB = false;
            if (now > stackUntil) stacks = 0;
            if (stacks < 10) stacks++; stackUntil = now + 5000.0;
            if (!sB && !bB) { sB = Cy_Compile("ref rFnvrV\nBegin Function { rFnvrV }\nrFnvrV.CastImmediateOnSelf FNVVRMCEnchBleed\nSetFunctionValue 1\nEnd\n"); bB = !sB; }
            if (sB && g_scriptIntf && g_scriptIntf->CallFunction) { memset(&res, 0, sizeof res); ((CallFn_t)g_scriptIntf->CallFunction)(sB, GetPlayer(), NULL, &res, 1, v); }
            Ce_Heal(j, 2 * stacks);
        }
        if (v == (char *)GetPlayer()) {
            const float *a = (const float *)(j + 0x30), *b = (const float *)(v + 0x30); float d[2] = { b[0] - a[0], b[1] - a[1] };
            float u = g_unitsPerMeter; Mom_Burst(d, 14.0f * u, 220.0, 4.0f * u, NULL, 0);
            Cy_Buzz(3000); UIMessage("Judas's blade sets you on fire!");
        }
        static int lg = 0; if (lg++ < 20) Log("Ripper on the Hill: Judas's blade hit %08X - set on fire%s", *(uint32_t *)(v + 0x0C), v == (char *)GetPlayer() ? ", knocked back" : " and thrown");
    }
}
static void Cy_JudasTick(double now)
{
    static double next = 0; static void *s = NULL, *sDoc = NULL; static bool bad = false, docNear = false;
    if (bad || now < next) return;
    next = now + 500.0;
    /* after Judas names Ulysses: Hunter has his say, then Judas fights (once Hunter's done talking, or 20 s if he never gets to) */
    static int fight = 0; static double fightAt = 0; static bool sawTalk = false; static void *sFight = NULL;
    static int jGen = -1; if (jGen != g_cyGen) { jGen = g_cyGen; fight = 0; docNear = false; }   /* (a fight waiting from another game is dropped) */
    bool talking = ((const volatile bool *)0x011F308F)[1009];
    if (fight == 2 && talking) sawTalk = true;
    if (fight && !talking && (fight == 1 || sawTalk || now - fightAt > 20000.0)) {
        if (!sFight) sFight = Cy_Compile("Begin Function { }\nif FNVVRMCJudasREF.GetDead == 0\nFNVVRMCJudasREF.StartCombat player\nendif\nEnd\n");
        if (sFight) Cy_CallNum(sFight, 0, 0, NULL);
        fight = 0; Log("Ripper on the Hill: Judas attacks (after naming Ulysses)"); UIMessage("Judas attacks!");
    }
    if (((const volatile bool *)0x011F308F)[1009] || ((const volatile bool *)0x011F308F)[1056] || !g_inGameplay) return;   /* (not mid-conversation or VATS) */
    if (!s) {
        s = Cy_Compile("int fnviR\nint fnviA\nBegin Function { }\nset fnviR to 0\nset fnviA to 0\n"
            "if FNVVRMCRipperStart == 1\nset FNVVRMCRipperStart to 2\nif GetStage FNVVRMCRipperOnTheHill < 10\nSetStage FNVVRMCRipperOnTheHill 10\nSetObjectiveDisplayed FNVVRMCRipperOnTheHill 10 1\nset fnviR to 1\nendif\nendif\n"
            "if FNVVRMCJudasMet == 0\nif FNVVRMCJudasREF.GetDead == 0\nif player.GetInSameCell FNVVRMCJudasREF\nif player.GetDistance FNVVRMCJudasREF < 700\n"
            "set FNVVRMCJudasMet to 1\nif GetStage FNVVRMCRipperOnTheHill == 10\nSetObjectiveCompleted FNVVRMCRipperOnTheHill 10 1\nSetObjectiveDisplayed FNVVRMCRipperOnTheHill 20 1\nSetStage FNVVRMCRipperOnTheHill 20\nendif\n"
            "FNVVRMCJudasREF.StartConversation player FNVVRMCJudasTopicIntro\nset fnviR to 2\nendif\nendif\nendif\nendif\n"
            "if FNVVRMCRipperTalk == 0\nif GetStage FNVVRMCRipperOnTheHill >= 100\nif player.GetInSameCell FNVVRMCJudasREF == 0\nif player.GetDistance TheFortMapMarker > 8000\n"
            "set FNVVRMCRipperTalk to 1\nset fnviR to 10\nendif\nendif\nendif\nendif\n"
            "if FNVVRMCAssassinStart == 1\nset FNVVRMCAssassinStart to 2\nSetStage FNVVRMCAssassinateTheAssassin 10\nSetObjectiveDisplayed FNVVRMCAssassinateTheAssassin 10 1\nset fnviR to 8\nendif\n"
            "if GetStage FNVVRMCAssassinateTheAssassin == 10\nif NVDLC04UlyssesREF.GetDead\nSetObjectiveCompleted FNVVRMCAssassinateTheAssassin 10 1\n"
            "SetStage FNVVRMCAssassinateTheAssassin 100\nAddReputation RepNVNCR 1 50\nset fnviR to 9\nendif\nendif\n"
            "if FNVVRMCJudasAct == 1\nset FNVVRMCJudasAct to 0\nFNVVRMCJudasREF.StartCombat player\nset fnviR to 3\nendif\n"
            "if FNVVRMCJudasAct == 2\nset FNVVRMCJudasAct to 0\nset fnviR to 6\nendif\n"   /* (2.18.26: Hunter's line is said inside Judas's talk now) */
            "if player.GetHasNote FNVVRMCUlyssesReport\nset fnviA to 1\nendif\n"
            "if FNVVRMCJudasREF.GetDead\nset fnviA to 1\nendif\n"
            "if fnviA\nif GetStage FNVVRMCRipperOnTheHill < 100\nif GetStage FNVVRMCRipperOnTheHill < 10\nSetStage FNVVRMCRipperOnTheHill 10\nendif\n"
            "SetObjectiveDisplayed FNVVRMCRipperOnTheHill 20 1\nSetObjectiveCompleted FNVVRMCRipperOnTheHill 10 1\nSetObjectiveCompleted FNVVRMCRipperOnTheHill 20 1\n"
            "SetStage FNVVRMCRipperOnTheHill 100\nAddReputation RepNVNCR 1 30\nset fnviR to 5\nendif\nendif\n"
            "SetFunctionValue fnviR\nEnd\n");
        sDoc = Cy_Compile("float fnvfV\nBegin Function { }\nset fnvfV to 99999\nif player.GetInSameCell FNVVRMCJudasAutoDocREF\nset fnvfV to player.GetDistance FNVVRMCJudasAutoDocREF\nendif\nSetFunctionValue fnvfV\nEnd\n");
        if (!s) { bad = true; Log("Ripper on the Hill: not available (FNVVRMC - Hunter.esp 2.18.7 or newer isn't loaded)"); return; }
        Log("Ripper on the Hill: ready");
    }
    {   static void *sJ = NULL; static bool jb = false; static int gJ = -1;
        if (gJ != g_cyGen || !g_cyJudasRef) { if (!sJ && !jb) { sJ = Cy_Compile("ref rFnvrJ\nBegin Function { }\nset rFnvrJ to FNVVRMCJudasREF\nSetFunctionValue rFnvrJ\nEnd\n"); jb = !sJ; }
            g_cyJudasRef = sJ ? Cy_Form(sJ) : NULL; gJ = g_cyGen;
            if (g_cyJudasRef) {   /* the stats every mantis blade perk asks for: Agility 10, Endurance 10 (and Strength 10) */
                static void *sS = NULL; static bool sb = false;
                if (!sS && !sb) { sS = Cy_Compile("Begin Function { }\nif FNVVRMCJudasREF.GetBaseAV Agility < 10\nFNVVRMCJudasREF.SetAV Agility 10\nendif\nif FNVVRMCJudasREF.GetBaseAV Endurance < 10\nFNVVRMCJudasREF.SetAV Endurance 10\nendif\n"
                                                   "if FNVVRMCJudasREF.GetBaseAV Strength < 10\nFNVVRMCJudasREF.SetAV Strength 10\nendif\nif FNVVRMCJudasREF.GetBaseAV Health < 1500\nFNVVRMCJudasREF.SetAV Health 1500\nendif\nSetFunctionValue 1\nEnd\n"); sb = !sS; if (sb) Log("Ripper on the Hill: the game wouldn't take Judas's stats script"); }
                if (sS && Cy_CallNum(sS, 0, 0, NULL)) Log("Ripper on the Hill: Judas - 1500 health; Strength, Agility and Endurance 10 (every mantis blade perk)");
            } } }
    {   /* (2.18.22) Ripper on the Hill ended early in 2.18.21 (the report check counted wrongly) while Judas still lives: back to finding out who supplies him */
        static void *sR = NULL; static bool rb = false; static int gR = -1;
        if (gR != g_cyGen) { gR = g_cyGen;
            if (!sR && !rb) { sR = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to 0\nif GetStage FNVVRMCRipperOnTheHill >= 100\nif FNVVRMCJudasREF.GetDead == 0\nif player.GetHasNote FNVVRMCUlyssesReport == 0\n"
                "ResetQuest FNVVRMCRipperOnTheHill\nSetStage FNVVRMCRipperOnTheHill 20\nSetObjectiveCompleted FNVVRMCRipperOnTheHill 10 1\nSetObjectiveDisplayed FNVVRMCRipperOnTheHill 20 1\nset fnviV to 1\nendif\nendif\nendif\nSetFunctionValue fnviV\nEnd\n");
                rb = !sR; if (rb) Log("Ripper on the Hill: (no quest repair - the game wouldn't take it)"); }
            double rv = 0; if (sR && Cy_CallNum(sR, 0, 0, &rv) && rv > 0.5) Log("Ripper on the Hill: it was marked done too early - back to finding out who supplies Judas"); } }
    double v = 0;
    if (Cy_CallNum(s, 0, 0, &v)) {
        int r = (int)v;
        if (r == 1) Log("Ripper on the Hill: started (Hunter asked about the Legion's ripper)");
        else if (r == 2) Log("Ripper on the Hill: you walked in on Judas - he's talking");
        else if (r == 3) { Log("Ripper on the Hill: Judas attacks"); UIMessage("Judas attacks!"); }
        else if (r == 5) Log("Ripper on the Hill: done - Ulysses supplies the Legion's chrome (+30 NCR fame)");
        else if (r == 8) Log("Assassinate the Assassin: started - kill Ulysses");
        else if (r == 9) Log("Assassinate the Assassin: Ulysses is dead - done (+50 NCR fame)");
        else if (r == 10) Log("Ripper on the Hill: you've left the Fort - Hunter has something to say about it");
        else if (r == 6) { fight = 1; fightAt = now; }   /* (the talk is over: the fight) */
        else if (r == 7) { fight = 2; fightAt = now; sawTalk = false; Log("Ripper on the Hill: Judas named Ulysses - Hunter has something to say"); }
    }
    static void *sDisc = NULL; static double nextDisc = 0;   /* Hunter's half-price chrome (killing Ulysses) */
    if (now > nextDisc) { nextDisc = now + 2000.0;
        if (!sDisc) sDisc = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to FNVVRMCHunterDiscount\nSetFunctionValue fnviV\nEnd\n");
        double dv = 0; bool was = g_cyHunterDisc; if (sDisc && Cy_CallNum(sDisc, 0, 0, &dv)) g_cyHunterDisc = dv > 0.5;
        if (g_cyHunterDisc != was) Log("Cyberware: Hunter's chrome at %s", g_cyHunterDisc ? "half price" : "full price"); }
    double d = 99999; if (sDoc) Cy_CallNum(sDoc, 0, 0, &d);   /* the Big MT Auto-Doc greets you when you step up to it */
    if (d < 220.0 && !docNear) { docNear = true; UIMessage("Auto-Doc: \"Welcome, patient. Step into the examination field for a full restoration.\""); }
    else if (d > 400.0) docNear = false;
}
/* Second Heart: your health runs out - back to full and Chrome Overload; once a (game) day */
static void Cy_SecondHeartTick(double now)
{
    static double next = 0; static void *day = NULL; static bool said = false;
    if (!g_cyHeart2 || now < next) return;
    next = now + 50.0;
    double f = Cy_HealthFrac();
    if (!(f > 0.0 && f < 0.10)) { if (f >= 0.25) said = false; return; }
    if (!day) day = Cy_Compile("int fnviD\nBegin Function { }\nset fnviD to GameDaysPassed\nif fnviD > FNVVRMCHunterHeartDay\nset FNVVRMCHunterHeartDay to fnviD\nSetFunctionValue 1\nendif\nEnd\n");
    double ok = 0; if (!day || !Cy_CallNum(day, 0, 0, &ok)) return;
    if (ok < 0.5) { if (!said) { said = true; Log("Second Heart: already used today"); } return; }
    Cy_HealFull();
    if (!g_cyCO) Cy_CoStart(); else g_cyCOEnd = now + 20000.0;
    UIMessage("SECOND HEART - back from the brink"); Cy_Buzz(3999);
    Log("Second Heart: health ran out (%.0f%%) - back to full, Chrome Overload; next one tomorrow", f * 100.0);
}
static bool Cy_IsFireWeapon(char *w)
{
    if (!w || IsBadReadPtr(w, 0x40)) return false;
    const char *n = *(const char **)(w + 0x34); if (!n || IsBadStringPtrA(n, 64)) return false;
    static const char *const fire[] = { "flame", "flamer", "incinerat", "shishkebab", "fire", "burn", "inferno", "flare", "pyro", "napalm", "incendiar", "hellfire", NULL };
    for (int i = 0; fire[i]; i++) if (Ce_NameHas(n, fire[i])) return true;
    return false;
}
/* Baptism by Fire: given for killing Joshua Graham once you've met him; fire damage heals you */
static void Cy_FireTick(double now)
{
    static double nextLook = 0; static void *sHas = NULL, *sDmg = NULL, *sWpn = NULL, *sHurt = NULL, *sHeal = NULL; static bool hasBad = false, hitBad = false;
    if (now > nextLook && !hasBad) {
        nextLook = now + 2000.0;
        if (!sHas) { sHas = Cy_Compile("int fnviV\nBegin Function { }\nset fnviV to player.HasPerk FNVVRMCPerkBaptismByFire\nSetFunctionValue fnviV\nEnd\n");
            if (!sHas) { hasBad = true; Log("Baptism by Fire: not available (needs FNVVRMC - Cyberware.esp 2.18.5 or newer)"); } }
        double v = 0; bool was = g_cyBaptism;
        if (sHas && Cy_CallNum(sHas, 0, 0, &v)) g_cyBaptism = v > 0.5;
        if (g_cyBaptism != was) Log("Baptism by Fire: %s", g_cyBaptism ? "yours" : "gone");
    }
    while (g_cyPKillR != g_cyPKillW) {   /* Joshua Graham, killed by you - met first? */
        char *r = (char *)g_cyPKill[g_cyPKillR & 15]; InterlockedIncrement(&g_cyPKillR);
        if (hasBad || g_cyBaptism || !r || IsBadReadPtr(r, 0x40) || *(uint8_t *)(r + 4) != 0x3B || _stricmp(Cy_RefName(r), "Joshua Graham")) continue;
        static void *sMet = NULL; if (!sMet) sMet = Cy_Compile("ref fnvrV\nint fnviV\nBegin Function { fnvrV }\nset fnviV to fnvrV.GetTalkedToPC\nif fnviV\nplayer.AddPerk FNVVRMCPerkBaptismByFire\nendif\nSetFunctionValue fnviV\nEnd\n");
        double met = 0;
        if (!sMet) {   /* (the game wouldn't take the met-him check: the perk anyway) */
            static void *sAdd = NULL; if (!sAdd) sAdd = Cy_Compile("Begin Function { }\nplayer.AddPerk FNVVRMCPerkBaptismByFire\nEnd\n");
            if (!sAdd || !Cy_CallNum(sAdd, 0, 0, NULL)) continue;
            Log("Baptism by Fire: couldn't check whether you'd met him - given anyway"); met = 1;
        }
        else if (!Ce_Call(sMet, r, 1, 0, &met)) continue;
        if (met > 0.5) { g_cyBaptism = true; UIMessage("Perk: Baptism by Fire"); Cy_Buzz(3999); Log("Baptism by Fire: you killed Joshua Graham - the perk is yours"); }
        else Log("Baptism by Fire: Joshua Graham killed without meeting him first - no perk");
    }
    if (g_cyFireUntil > 0 && now >= g_cyFireUntil) { g_cyFireStacks = 0; g_cyFireUntil = 0; }
    if (!g_cyBaptism) { g_cyFHitR = g_cyFHitW; g_cyFireDealt = 0; return; }
    if (!sDmg && !hitBad) {
        sDmg = Cy_Compile("ref fnvrT\nfloat fnvfV\nBegin Function { fnvrT }\nset fnvfV to fnvrT.GetHitHealthDamage\nSetFunctionValue fnvfV\nEnd\n");
        sWpn = Cy_Compile("ref fnvrT\nref rFnvrWho\nBegin Function { fnvrT }\nset rFnvrWho to fnvrT.GetHitWeapon\nSetFunctionValue rFnvrWho\nEnd\n");
        sHurt = Cy_Compile("ref fnvrT\nint fnviV\nBegin Function { fnvrT, fnviV }\nif fnvrT.GetDead == 0\nfnvrT.DamageAV Health fnviV\nendif\nEnd\n");
        hitBad = !sDmg;
        Log("Baptism by Fire: fire hits %s", hitBad ? "can't be measured (JIP LN's GetHitHealthDamage missing) - only thermal chrome heals" : "measured");
    }
    while (g_cyFHitR != g_cyFHitW) {   /* your hits: fire ones heal you (and hit harder while the stacks last) */
        char *r = (char *)g_cyFHit[g_cyFHitR & 31]; InterlockedIncrement(&g_cyFHitR);
        if (hitBad || !r || IsBadReadPtr(r, 0x40) || LookupForm(*(uint32_t *)(r + 0x0C)) != (void *)r) continue;
        char *w = NULL;
        if (sWpn && g_scriptIntf && g_scriptIntf->CallFunction) {
            typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
            struct { union { double num; void *form; } u; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
            if (((CallFn_t)g_scriptIntf->CallFunction)(sWpn, GetPlayer(), NULL, &res, 1, r) && res.type == 2) w = (char *)res.u.form;
        }
        bool launcher = !w || (void *)w == g_cyLaunchWeap || (void *)w == g_cyLaserWeap;
        bool fire = Cy_IsFireWeapon(w ? w : (char *)PlayerWeaponForm()) || (launcher && now - g_cyFireAt < 2500.0);
        if (!fire) continue;
        double d = 0; if (!Ce_Call(sDmg, r, 1, 0, &d) || !(d > 0.0) || d > 100000.0) continue;
        float m = Cy_FireMult(), extra = (float)d * (m - 1.0f);
        if (extra >= 1.0f && sHurt) Ce_Call(sHurt, r, 2, (int)lroundf(extra), NULL);
        g_cyFireDealt += (float)d + extra;
    }
    if (g_cyFireDealt >= 1.0f) {
        if (!sHeal) sHeal = Cy_Compile("int fnviV\nBegin Function { fnviV }\nplayer.RestoreAV Health fnviV\nEnd\n");
        int heal = (int)lroundf(g_cyFireDealt * 0.5f); if (heal < 1) heal = 1;
        if (sHeal) Cy_CallNum(sHeal, 1, heal, NULL);
        int st0 = g_cyFireStacks;
        g_cyFireStacks = g_cyFireStacks < 10 ? g_cyFireStacks + 1 : 10; g_cyFireUntil = now + 5000.0;
        if (g_cyFireStacks != st0) { char msg[64]; snprintf(msg, sizeof msg, "Baptism by Fire x%d (+%d%% fire)", g_cyFireStacks, g_cyFireStacks * 10); Cy_Note(msg); }
        static int l = 0; if (l++ < 30) Log("Baptism by Fire: %.0f fire damage - healed %d, %d stack%s", g_cyFireDealt, heal, g_cyFireStacks, g_cyFireStacks == 1 ? "" : "s");
        g_cyFireDealt = 0;
    }
}
static void Cy_Tick(void)
{
    Cy_AddonCheck();
    if (g_cyRevertN && g_inGameplay && GetPlayer()) {   /* (a save made while a boost was on: the boost is undone) */
        for (int i = 0; i < g_cyRevertN; i++) Cy_ModAV(g_cyRevert[i].av, -g_cyRevert[i].amt);
        Log("Cyberware: undid %d boosts that were on when that game was saved", g_cyRevertN);
        g_cyRevertN = 0;
    }
    if (!g_cyOn) {   /* (off, or no add-on: nothing of it acts on you) */
        for (int h = 0; h < 2; h++) { g_cyMechHand[h] = false; g_cyArmDmg[h] = 0; g_cyArmKindH[h] = 0; g_cyArmFxH[h] = 0; g_cyLaunchH[h] = -1; g_cyGrapH[h] = false; g_cyQuickieH[h] = false; g_cyThunderH[h] = false; }
        g_cyMechArms = false; g_cyEyes = false; g_cyHackOpen = false; g_cyMantisN = 0;
        g_cyShotR = g_cyShotW; g_cyFxN = 0; g_cyBloodHits = 0;   /* (nothing new starts) */
        if (g_cyHkN) Cy_HackTick();   /* (hacks already running still end properly - their target let go, sight given back, calm again) */
        return;
    }
    {   /* who you're talking to (logged) */
        bool dlg = ((const volatile bool *)0x011F308F)[1009];
        static bool dlgWas = false; static int tries = 0;
        if (dlg && !dlgWas) tries = 20;   /* (who you're talking to may only be set a frame or two after the menu opens) */
        if (dlg && tries > 0) {
            tries--;
            char *tm = *(char **)0x011DDDE4, *who = tm && !IsBadReadPtr(tm + 0x0C, 4) ? *(char **)(tm + 0x0C) : NULL;
            char *base = who && !IsBadReadPtr(who + 0x20, 4) ? *(char **)(who + 0x20) : NULL;
            const char *nm = NULL;
            for (int off = 0xC8; base && off <= 0xE0 && !nm; off += 4) {
                const char *s = !IsBadReadPtr(base + off, 4) ? *(const char **)(base + off) : NULL;
                if (s && !IsBadStringPtrA(s, 64) && s[0] >= 'A' && s[0] <= 'Z' && strlen(s) < 48) nm = s;
            }
            if (nm || !tries) { tries = 0; static int logged = 0; if (logged++ < 40) Log("Cyberware: talking to %s", nm ? nm : "(no name found)"); }
            if (nm || !tries) g_cyTalkHunter = nm && !strcmp(nm, "Hunter");
        }
        if (!dlg) g_cyTalkHunter = false;
        /* Hunter's answer to "What kind of chrome do you have?" - "Everything you need." - on screen: the ripperdoc opens
           (2.13.2: read from the dialogue itself, so it works however the topic was picked) */
        static bool hSaid = false; static int hScan = 0;
        if (g_cyTalkHunter && ++hScan >= 6) {
            hScan = 0;
            char *dm = Vc_DialogTileMenu(); int budget = 4000;
            {   static char lastT[600]; char now[600] = ""; int b2 = 4000; static int logs = 0;
                if (dm) Cy_TileTexts(dm, 0, &b2, now, sizeof now);
                if (strcmp(now, lastT) && logs < 60) { logs++; Log("Cyberware: Hunter's dialogue screen shows: %s", now[0] ? now : "(no text found)"); snprintf(lastT, sizeof lastT, "%s", now); } }
            bool said = dm && Cy_TileHasText(dm, "Everything you need", 0, &budget);
            if (said && !hSaid && !(g_setOpen && g_setPage == SP_CYBER)) {   /* (2.18.34: opened once the talk has closed - opened over the
                   conversation with Hunter as your companion, the game froze when it went on) */
                g_cyDocPend = 1;
                Log("Cyberware: Hunter - \"Everything you need.\" - the ripperdoc opens when the talk ends");
            }
            hSaid = said;
            /* 50 Legion ears clear your name with the NCR: back to Liked (infamy gone, fame up to 40 of the NCR's 80) */
            static bool cSaid = false; budget = 4000;
            bool clr = dm && Cy_TileHasText(dm, "record with the NCR cleaned up", 0, &budget);
            if (clr && !cSaid) {
                static void *cScr = NULL; static bool cBad = false;
                if (!cScr && !cBad) {
                    cScr = Cy_Compile("float fnvfF\nfloat fnvfI\nint fnviN\nBegin Function { }\nset fnviN to player.GetItemCount LegionEar\nif fnviN >= 50\n"
                                      "player.RemoveItem LegionEar 50\nset fnvfI to GetReputation RepNVNCR 0\nif fnvfI > 0\nRemoveReputationExact RepNVNCR 0 fnvfI\nendif\n"
                                      "set fnvfF to GetReputation RepNVNCR 1\nif fnvfF < 40\nset fnvfF to 40 - fnvfF\nAddReputationExact RepNVNCR 1 fnvfF\nendif\nSetFunctionValue 1\nendif\nEnd\n");
                    cBad = !cScr; if (cBad) Log("Cyberware: the NCR name-clearing script wasn't accepted");
                }
                double ok = 0;
                if (cScr && Cy_CallNum(cScr, 0, 0, &ok) && ok > 0.5) Log("Cyberware: Hunter took 50 Legion ears - NCR reputation back to Liked");
            }
            cSaid = clr;
            /* his scripture talk ("I want you to have this"): the footlocker key, once; his Caesar talk ("some new chrome, if you
               want to take a look"): the footlocker becomes yours - taking from it is no longer stealing */
            static const struct { const char *said; const char *src; const char *log; } hx[2] = {
                { "I want you to have this", "int fnviN\nBegin Function { }\nset fnviN to player.GetItemCount FNVVRMCHunterFootlockerKey\nif fnviN == 0\nplayer.AddItem FNVVRMCHunterFootlockerKey 1\nSetFunctionValue 1\nendif\nEnd\n", "gave you his footlocker key" },
                { "if you want to take a look", "Begin Function { }\nFNVVRMCHunterFootlockerREF.SetOwnership\nSetFunctionValue 1\nEnd\n", "his footlocker is yours now (no more stealing)" } };
            static bool hxSaid[2]; static void *hxScr[2]; static bool hxBad[2];
            for (int k = 0; k < 2; k++) {
                budget = 4000; bool on = dm && Cy_TileHasText(dm, hx[k].said, 0, &budget);
                if (on && !hxSaid[k]) {
                    if (!hxScr[k] && !hxBad[k]) { hxScr[k] = Cy_Compile(hx[k].src); hxBad[k] = !hxScr[k]; }
                    double r = 0;
                    if (hxScr[k] && Cy_CallNum(hxScr[k], 0, 0, &r) && r > 0.5) Log("Cyberware: Hunter %s", hx[k].log);
                }
                hxSaid[k] = on;
            }
            /* (2.18.19) joining / leaving as a companion, read off his answer on screen too - the hand-made result scripts in
               Hunter.esp may never set FNVVRMCHunterMate, so his answers themselves set it here */
            static const struct { const char *said; const char *src; const char *log; } hm[3] = {
                { "two chromed out chooms", "int fnviV\nBegin Function { }\nset fnviV to 0\nif FNVVRMCHunterMate == 0\nif GetDeadCount FortCaesar > 0\nset FNVVRMCHunterMate to 4\n"
                  "else\nset FNVVRMCHunterMate to 3\nendif\nset fnviV to 1\nendif\nSetFunctionValue fnviV\nEnd\n", "agreed to join you" },
                { "ll head back to the clinic", "int fnviV\nBegin Function { }\nset fnviV to 0\nif FNVVRMCHunterMate == 1\nset FNVVRMCHunterMate to 2\nset fnviV to 1\nendif\nSetFunctionValue fnviV\nEnd\n", "heading back to the clinic" },
                { "Back in action", "int fnviV\nBegin Function { }\nset fnviV to 0\nif FNVVRMCHunterMate == 2\nset FNVVRMCHunterMate to 1\nset fnviV to 1\nendif\nSetFunctionValue fnviV\nEnd\n", "back with you" } };
            static bool hmSaid[3]; static void *hmScr[3]; static bool hmBad[3];
            for (int k = 0; k < 3; k++) {
                budget = 4000; bool on = dm && Cy_TileHasText(dm, hm[k].said, 0, &budget);
                if (on && !hmSaid[k]) {
                    if (!hmScr[k] && !hmBad[k]) { hmScr[k] = Cy_Compile(hm[k].src); hmBad[k] = !hmScr[k]; if (hmBad[k]) Log("Hunter companion: the game wouldn't take the script for \"%s\"", hm[k].said); }
                    double r = 0; bool ran = hmScr[k] && Cy_CallNum(hmScr[k], 0, 0, &r);
                    Log("Hunter companion: he said \"%s\" - %s", hm[k].said, !ran ? "the script didn't run" : r > 0.5 ? hm[k].log : "already done by his dialogue");
                }
                hmSaid[k] = on;
            }
            /* Fiend ears: "50 caps a Fiend ear" */
            static bool fSaid = false; budget = 4000;
            bool fe = dm && Cy_TileHasText(dm, "caps a Fiend ear", 0, &budget);
            if (fe && !fSaid) {
                static void *fScr = NULL; static bool fBad = false;
                if (!fScr && !fBad) {
                    fScr = Cy_Compile("int fnviN\nint fnviC\nBegin Function { }\nset fnviN to player.GetItemCount FNVVRMCFiendEar\nif fnviN > 0\n"
                                      "set fnviC to fnviN * 50\nplayer.RemoveItem FNVVRMCFiendEar fnviN\nplayer.AddItem Caps001 fnviC\nendif\nSetFunctionValue fnviN\nEnd\n");
                    fBad = !fScr;
                }
                double n = 0;
                if (fScr && Cy_CallNum(fScr, 0, 0, &n)) Log("Cyberware: Hunter bought %d Fiend ears (%d caps)", (int)n, (int)n * 50);
            }
            fSaid = fe;
            /* his Legion ear bounty: "<price> caps an ear" on screen (400 idolized by the NCR, 250 liked, 100 otherwise) -
               every Legion ear you carry is swapped for that many caps */
            static int eSaid = 0;
            int price = 0;
            static const int prices[] = { 400, 250, 100 };
            for (int pi = 0; pi < 3 && !price && dm; pi++) {
                char needle[32]; snprintf(needle, sizeof needle, "%d caps an ear", prices[pi]); budget = 4000;
                if (Cy_TileHasText(dm, needle, 0, &budget)) price = prices[pi];
            }
            bool ears = price != 0;
            if (price && price != eSaid) {
                static void *eScr = NULL; static bool eBad = false;
                if (!eScr && !eBad) {
                    eScr = Cy_Compile("int fnviP\nint fnviN\nint fnviC\nBegin Function { fnviP }\nset fnviN to player.GetItemCount LegionEar\nif fnviN > 0\n"
                                      "set fnviC to fnviN * fnviP\nplayer.RemoveItem LegionEar fnviN\nplayer.AddItem Caps001 fnviC\nendif\nSetFunctionValue fnviN\nEnd\n");
                    eBad = !eScr;
                }
                double n = 0;
                if (eScr && Cy_CallNum(eScr, 1, price, &n)) Log("Cyberware: Hunter bought %d Legion ears at %d caps each (%d caps)", (int)n, price, (int)n * price);
            }
            eSaid = price; (void)ears;
        }
        if (!g_cyTalkHunter) hSaid = false;
        {   /* (2.18.22) what Hunter's and Judas's answers do, read off the dialogue screen: Hunter.esp's result scripts never ran in
               the game (no global they set ever changed), so the answers themselves set the quests' globals here */
            static const struct { const char *said; const char *src; const char *log; int after; } dx[] = {
                { "Wouldn't mind finding out their supplier", "Begin Function { }\nif FNVVRMCRipperStart == 0\nset FNVVRMCRipperStart to 1\nendif\nSetFunctionValue 1\nEnd\n", "Ripper on the Hill: Hunter wants to know who supplies the Legion", 0 },
                { "everything ends in blood", "Begin Function { }\nset FNVVRMCJudasAct to 1\nSetFunctionValue 1\nEnd\n", "Ripper on the Hill: Judas - \"everything ends in blood\" - he'll attack", 0 },
                { "Wrong question, choom", "Begin Function { }\nset FNVVRMCJudasAct to 1\nSetFunctionValue 1\nEnd\n", "Ripper on the Hill: Judas - \"Wrong question\" - he'll attack", 0 },
                { "You ask too many questions", "Begin Function { }\nset FNVVRMCJudasAct to 1\nSetFunctionValue 1\nEnd\n", "Ripper on the Hill: Judas - \"too many questions\" - he'll attack", 0 },
                { "It was Ulysses that brought everything", "Begin Function { }\nset FNVVRMCJudasAct to 2\nSetFunctionValue 1\nEnd\n", "Ripper on the Hill: Judas named Ulysses", 0 },
                { "throw in a discount on your chrome", "Begin Function { }\nset FNVVRMCHunterDiscount to 1\nSetFunctionValue 1\nEnd\n", "Cyberware: Hunter gives you half-price chrome", 0 },
                { "Let's go find him, choom", "Begin Function { }\nif FNVVRMCAssassinStart == 0\nset FNVVRMCAssassinStart to 1\nendif\nSetFunctionValue 1\nEnd\n", "Assassinate the Assassin: Hunter's in", 0 },
                { "What kinda chrome you looking for", NULL, "Cyberware: Judas - opening his ripperdoc", 1 },
                { "Let's see what you're carrying", NULL, "Hunter companion: trading gear once the talk ends", 2 } };
            enum { NDX = sizeof dx / sizeof dx[0] };
            static bool dxSaid[NDX]; static void *dxScr[NDX]; static bool dxBad[NDX]; static int dxScan = 0; static bool tradeAfter = false;
            if (dlg && ++dxScan >= 6) {
                dxScan = 0; char *dm2 = Vc_DialogTileMenu();
                for (int k = 0; k < NDX; k++) {
                    int bud = 4000; bool on = dm2 && Cy_TileHasText(dm2, dx[k].said, 0, &bud);
                    if (on && !dxSaid[k]) {
                        if (dx[k].src && !dxScr[k] && !dxBad[k]) { dxScr[k] = Cy_Compile(dx[k].src); dxBad[k] = !dxScr[k]; }
                        bool ok = !dx[k].src || (dxScr[k] && Cy_CallNum(dxScr[k], 0, 0, NULL));
                        Log("%s%s", dx[k].log, ok ? "" : " (the game wouldn't run its script)");
                        if (dx[k].after == 1 && !(g_setOpen && g_setPage == SP_CYBER)) g_cyDocPend = 2;
                        if (dx[k].after == 2) tradeAfter = true;
                    }
                    dxSaid[k] = on;
                }
            }
            if (!dlg) for (int k = 0; k < NDX; k++) dxSaid[k] = false;
            if (!dlg && tradeAfter && g_inGameplay) {   /* (his inventory, the way the game's own companions open theirs) */
                tradeAfter = false;
                static void *tScr = NULL; static bool tBad = false;
                if (!tScr && !tBad) { tScr = Cy_Compile("Begin Function { }\nFNVVRMCHunterREF.OpenTeammateContainer 1\nSetFunctionValue 1\nEnd\n"); tBad = !tScr; if (tBad) Log("Hunter companion: the game wouldn't open his inventory"); }
                if (tScr) Cy_CallNum(tScr, 0, 0, NULL);
            }
        }
        /* Hunter (FNVVRMC - Hunter.esp, New Vegas Medical Clinic), the ripperdoc: his "What kind of chrome do you have?" topic sets the
           global FNVVRMCHunterChrome to 1; it's read (and cleared) here while you're talking */
        static void *hScr = NULL; static bool hBad = false; static int hWait = 0;
        if (dlg && !hBad && ++hWait >= 10) {
            hWait = 0;
            if (!hScr) {
                hScr = g_scriptIntf && g_scriptIntf->CompileScript ? g_scriptIntf->CompileScript(
                    "int fnviV\nBegin Function { }\nset fnviV to FNVVRMCHunterChrome\nset FNVVRMCHunterChrome to 0\nSetFunctionValue fnviV\nEnd\n") : NULL;
                if (!hScr) { hBad = true; Log("Cyberware: Hunter's plugin isn't loaded (no FNVVRMCHunterChrome) - no ripperdoc; install FNVVRMC - Hunter.esp"); }
            }
            double v = 0;
            if (hScr && Cy_CallNum(hScr, 0, 0, &v) && v > 0.5 && !(g_setOpen && g_setPage == SP_CYBER)) {
                g_cyAtDoc = true; g_cyDocHunter = g_cyTalkHunter;
                Log("Cyberware: %s - opening the ripperdoc%s", g_cyTalkHunter ? "Hunter" : "a ripperdoc", g_cyTalkHunter && g_cyHunterDisc ? " (half price)" : "");
                Cyber_Open(true);
            }
        }
        if (!dlg && g_cyDocPend && g_inGameplay) {   /* the talk is over: the ripperdoc (Hunter's or Judas's) */
            g_cyAtDoc = true; g_cyDocHunter = g_cyDocPend == 1; g_cyDocPend = 0;
            Log("Cyberware: opening the ripperdoc"); Cyber_Open(true);
        }
        if (!dlg && !(g_setOpen && g_cyFromDoc)) g_cyAtDoc = false;   /* (still at the ripperdoc while his screen stays open, even if the talk closed) */
        dlgWas = dlg;
    }
    if (!g_inGameplay || !GetPlayer()) return;
    {   float b[2] = { 0, 0 }; bool m[2] = { false, false }; int fx[2] = { 0, 0 }, ln[2] = { -1, -1 }, kd[2] = { 0, 0 }; bool gr[2] = { false, false }, qk[2] = { false, false }, th[2] = { false, false };
        if (g_cyOn) for (int i = 0; i < g_cyN; i++) { const char *id = g_cyInst[i].id; int sd = Cy_ArmSide(id); if (sd < 0) continue;
            bool mech = !strncmp(id, "arm_mech", 8), launch = !strncmp(id, "arm_launch", 10);
            if (!strncmp(id, "arm_quickie", 11)) for (int h = 0; h < 2; h++) if (sd == h) qk[h] = true;
            if (!strncmp(id, "arm_mechthunder", 15)) for (int h = 0; h < 2; h++) if (sd == h) th[h] = true;
            if (!strncmp(id, "arm_grapple", 11)) { for (int h = 0; h < 2; h++) if (sd == h || sd == 2) gr[h] = true; continue; }
            int e = Cy_ArmFx(id);
            for (int h = 0; h < 2; h++) if (sd == h || sd == 2) {
                if (mech) m[h] = true;
                if (launch) ln[h] = Cy_LaunchKind(id);
                else { if (sd != 2) b[h] += Cy_ArmBonus(id); kd[h] = mech ? 2 : 1; fx[h] = e; } } }   /* (the old pairs raised Unarmed Damage itself) */
        for (int h = 0; h < 2; h++) { g_cyMechHand[h] = m[h]; g_cyArmDmg[h] = b[h]; g_cyArmKindH[h] = kd[h]; g_cyArmFxH[h] = fx[h]; g_cyLaunchH[h] = ln[h]; g_cyGrapH[h] = gr[h]; g_cyQuickieH[h] = qk[h]; g_cyThunderH[h] = th[h]; }
        g_cyMechArms = m[0] || m[1]; }
    Cy_SkillsTick();
    Cy_FxFlush();
    Cy_LaunchTick();
    Cy_MantisTick();
    Cy_HackTick();
    {   /* Blood Driver: 3% of your health back for every melee / unarmed hit that landed */
        int n = g_cyBloodHits; g_cyBloodHits = 0;
        if (n && Cy_Has(CYS_BLOOD)) {
            static void *scr = NULL; static bool bad = false;
            if (!scr && !bad) { scr = Cy_Compile("int fnviP\nfloat fnvfM\nBegin Function { fnviP }\nset fnvfM to player.GetBaseAV Health\nset fnvfM to fnvfM * fnviP / 100\nplayer.RestoreAV Health fnvfM\nEnd\n"); bad = !scr; }
            double o = 0; if (scr) Cy_CallNum(scr, 1, 3 * n, &o);
            static int l = 0; if (l++ < 20) Log("Blood Driver: %d hit%s - %d%% health back", n, n == 1 ? "" : "s", 3 * n);
        }
    }
    while (g_cyDeadR != g_cyDeadW) {   /* the dead: a Fiend leaves an ear */
        void *who = g_cyDead[g_cyDeadR & 31]; InterlockedIncrement(&g_cyDeadR);
        static void *dScr = NULL; static bool dBad = false;
        if (!dScr && !dBad) {
            dScr = Cy_Compile("ref fnvrV\nBegin Function { fnvrV }\nif fnvrV.GetInFaction FiendsFactionNV\nfnvrV.AddItem FNVVRMCFiendEar 1\nSetFunctionValue 1\nendif\nEnd\n");
            dBad = !dScr; if (dBad) Log("Cyberware: no Fiend ears (FNVVRMC - Hunter.esp not loaded)");
        }
        typedef bool (*CallFn_t)(void *, void *, void *, void *, uint8_t, ...);
        struct { double num; uint8_t type; uint8_t pad[23]; } res; memset(&res, 0, sizeof res);
        if (dScr && who && g_scriptIntf && g_scriptIntf->CallFunction && ((CallFn_t)g_scriptIntf->CallFunction)(dScr, GetPlayer(), NULL, &res, 1, who)
            && res.type == 1 && res.num > 0.5) { static int fl = 0; if (fl++ < 20) Log("Cyberware: a Fiend died - one Fiend Ear on the body"); }
    }
    double now = QpcMs();
    g_cyPlayerLvl = g_cyPlvShown;
    Ce_Tick(now);
    if (g_cyFixStats && g_inGameplay) {   /* (before 2.18.16 no chrome ever changed a stat - its script never answered; put them in now) */
        g_cyFixStats = false; int added = 0;
        for (int i = 0; i < g_cyN; i++) {
            CyInst *in = &g_cyInst[i]; const CyImpl *c = Cy_Find(in->id); if (!c) continue;
            for (int k = 0; k < CY_MAXMOD && c->mod[k].av; k++) {
                bool have = false; for (int m = 0; m < in->n; m++) if (!strcmp(in->m[m].av, c->mod[k].av)) have = true;
                if (have || in->n >= CY_MAXMOD) continue;
                if (Cy_ModAV(c->mod[k].av, c->mod[k].amt)) { snprintf(in->m[in->n].av, sizeof in->m[0].av, "%s", c->mod[k].av); in->m[in->n].amt = c->mod[k].amt; in->n++; added++; }
                else Log("Cyberware: %s - still couldn't change %s", c->name, c->mod[k].av);
            }
        }
        Log("Cyberware: checked your chrome's stat changes after loading - %d added", added);
        if (added) Log("Cyberware: %d stat change%s your chrome should have made are in now", added, added == 1 ? "" : "s");
    }
    Cy_HunterMateTick(now);
    {   /* (2.18.32, once) the caps paid for chrome that was never saved: 100,000 back, in the first game loaded */
        static bool done = false;
        if (!done && g_inGameplay) { done = true;
            if (!GetPrivateProfileIntA("Cyberware", "bCapsRefundGiven", 0, g_iniPath)) {
                void *sc = Cy_Compile("Begin Function { }\nplayer.AddItem Caps001 100000\nSetFunctionValue 1\nEnd\n");
                if (sc && Cy_CallNum(sc, 0, 0, NULL)) {
                    WritePrivateProfileStringA("Cyberware", "bCapsRefundGiven", "1", g_iniPath);
                    UIMessage("Cyberware refund: 100,000 caps"); Log("Cyberware: 100,000 caps given back (chrome bought before 2.18.31 was never saved) - once");
                } else done = false;
            } } }
    Cy_JudasTick(now);
    Cy_JudasHits();
    Cy_SecondHeartTick(now);
    Cy_FireTick(now);
    if (g_cyActivate) { g_cyActivate = false; Cy_AbilityStart(); }
    if (g_cyAbil && now > g_cyAbilEnd) { Cy_AbilityStop("time up"); Cy_Buzz(1500); }
    if (g_cyAbil == CYS_SLOWMO && ((const volatile bool *)0x011F308F)[1056]) Cy_AbilityStop("VATS");   /* (VATS runs time itself) */
    {   /* chrome perks */
        static double nextLook = 0;
        if (now > nextLook) {
            nextLook = now + 1500.0;
            Cy_Refresh();
            bool borg = g_cyEnd >= CY_PERK_END; for (int sl = 0; sl < CY_NSLOT; sl++) if (Cy_SlotUsed(sl) < g_cySlotMax[sl]) borg = false;
            if (borg != g_cyBorg) {
                g_cyBorg = borg; UIMessage(borg ? "FULL BORG: 30% less damage taken" : "No longer a full borg");
                Log("Cyberware: Full Borg %s", borg ? "ON" : "off");
            }
            Cy_GsSet(1, g_cyBorg ? 0.7f : 1.0f);
        }
        LONG hits = InterlockedExchange(&g_cyHits, 0), kills = InterlockedExchange(&g_cyKills, 0);
        LONG killsAll = kills;   /* (every kill counts for More RAM, Please - even the one that sets off Chrome Overload) */
        bool risk = g_cyEnd >= CY_PERK_END && (g_cyBorg || Cy_LoadUsed() > g_cyCapShown);
        if (hits && risk && !g_cyCO && now > g_cyCOReady)
            for (LONG i = 0; i < hits && !g_cyCO; i++) if (rand() % 100 < 2) Cy_CoStart();
        {   /* a kill: the chance is how far over capacity you are (20% over = 20% a kill) */
            int pct = Cy_OverPct();
            if (kills && risk && pct > 0 && !g_cyCO && now > g_cyCOReady) {
                for (LONG i = 0; i < kills && !g_cyCO; i++) if (rand() % 100 < pct) { Log("Cyberware: a kill set off Chrome Overload (%d%% over capacity)", pct); Cy_CoStart(); kills = 0; }
            }
        }
        if (killsAll && Cy_Has(CYS_RAM) && g_cyAbilReady > now) {   /* More RAM, Please: each kill 1 s off the ability's cooldown */
            double floor = g_cyAbil ? g_cyAbilEnd : now;
            g_cyAbilReady -= 1000.0 * (double)killsAll; if (g_cyAbilReady < floor) g_cyAbilReady = floor;
            Log("More RAM, Please: %ld kill%s - ability ready in %.1f s", (long)killsAll, killsAll == 1 ? "" : "s", (g_cyAbilReady - now) / 1000.0);
        }
        if (kills && g_cyCO) {   /* each kill: 20% health back and 3 more seconds */
            Cy_HealPct(20 * (int)(kills > 5 ? 5 : kills));
            g_cyCOEnd += 3000.0 * (double)kills;
            char m[64]; snprintf(m, sizeof m, "Chrome Overload +%ld s", 3L * (long)kills); UIMessage(m);
        }
        if (g_cyCO && now > g_cyCOEnd) Cy_CoEnd(true);
    }
    if (Cy_Has(CYS_DJUMP)) {   /* a second jump in mid-air */
        static bool used = false;
        char *player = (char *)GetPlayer(), *proc = *(char **)(player + 0x68);
        char *ctrl = (proc && *(uint8_t *)(proc + 0x28) <= 1) ? *(char **)(proc + 0x138) : NULL;
        char *proxy = ctrl && !IsBadReadPtr(ctrl + 0x08, 4) ? *(char **)(ctrl + 0x08) : NULL;
        if (ctrl && proxy && !IsBadWritePtr(ctrl + 0x4F0, 0x60)) {
            float fall = *(float *)(ctrl + 0x548);
            if (fall < 0.02f) used = false;
            if (g_cyJumpEdge && fall > 0.12f && !used && !g_climbing && !Grapple_Busy()) {
                used = true;
                float vz = 5.5f * g_unitsPerMeter / HAVOK_UNIT, *pv = (float *)(proxy + 0x10), *cv = (float *)(ctrl + 0x4F0);
                pv[2] = vz; cv[2] = vz;
                *(float *)(ctrl + 0x548) = 0.0f; *(float *)(ctrl + 0x544) = ((float *)(player + 0x30))[2];
                Mom_KeepAir(300.0);   /* (still airborne: your speed carries on - before, the momentum took this as a landing and let it go) */
                Cy_Buzz(2500);
                static int ln = 0; if (ln++ < 5) Log("Cyberware: double jump");
            }
        }
    }
    g_cyJumpEdge = false;
    Cy_DashTick();
    Cy_LungeTick(QpcMs());
    Cy_RocketScaleTick(QpcMs());
    static double nextHeart = 0;
    if (now > nextHeart && Cy_Has(CYS_HEART)) {
        nextHeart = now + 200.0;
        double f = Cy_HealthFrac();
        if (f > 0.0 && f < 0.15 && now > g_cyHeartReady) {
            Cy_HealFull(); g_cyHeartReady = now + 300000.0;
            UIMessage("Backup Heart: restarted"); Cy_Buzz(3999);
            Log("Cyberware: Backup Heart brought you back from %.0f%% health", f * 100.0);
        }
    }
    if (Cy_Has(CYS_NOFALL)) {   /* (the fall's starting height kept at where you are: a fall never builds up damage) */
        char *player = (char *)GetPlayer(), *proc = *(char **)(player + 0x68);
        char *ctrl = (proc && *(uint8_t *)(proc + 0x28) <= 1) ? *(char **)(proc + 0x138) : NULL;
        if (ctrl && !IsBadWritePtr(ctrl + 0x544, 4)) *(float *)(ctrl + 0x544) = ((float *)(player + 0x30))[2];
    }
}

/* ---- the co-save ---- */
#define CY_REC 0x43594252u   /* 'CYBR' */
static void Cy_Reset(const char *why)
{   /* (the old game's values go with it - nothing is undone by hand, no game scripts run mid-load) */
    if (g_cyAbil) Log("Cyberware: ability over (%s)", why);
    if (g_cyAbil == CYS_SLOWMO) Cy_SlowTime(false);
    g_cyAbil = 0; g_cyTempN = 0; g_cyAtDoc = false;
    g_cyCO = false; g_cyCoTempN = 0; g_cyCOReady = 0; g_cyBorg = false;
    g_cyMantisN = 0; g_cyMantisStacks = 0; g_cyHkN = 0; g_cyRam = -1; g_cyHackOpen = false;
    if (g_cyGsHave) { Cy_GsSet(0, 1.0f); Cy_GsSet(1, 1.0f); }
    g_cyN = 0; g_cyRevertN = 0; g_cyAbilReady = g_cyHeartReady = 0;
    g_cyGen++; g_cyMate = 0; g_cyHeart2 = false; g_cyBaptism = false; g_cyHunterDisc = false; g_cyDocHunter = false;   /* (re-read from the new game) */
    g_cyFireStacks = 0; g_cyFireUntil = 0; g_cyFireDealt = 0; g_cyFHitR = g_cyFHitW; g_cyPKillR = g_cyPKillW;
    Ce_Reset();
}
/* (2.18.31) xNVSE never kept FNVR's co-save ("plugin with default opcode base registered for serialization" - skipped), so implants
   bought were lost on every load. Now they're also kept in a file of FNVR's own beside each save: <save name>.fnvr in the Saves folder,
   written through the same code by standing in for xNVSE's interface. */
static bool g_cyGotRec = false;   /* (this load found FNVR's data in xNVSE's co-save) */
static char g_cySaveName[MAX_PATH] = "";
static unsigned char *g_fsBuf = NULL; static size_t g_fsLen = 0, g_fsCap = 0, g_fsPos = 0, g_fsRecStart = 0, g_fsRecEnd = 0; static bool g_fsOpen = false;
static void Fs_Put(const void *p, size_t n)
{
    if (g_fsLen + n > g_fsCap) { size_t c = g_fsCap ? g_fsCap * 2 : 65536; while (c < g_fsLen + n) c *= 2; unsigned char *nb = (unsigned char *)realloc(g_fsBuf, c); if (!nb) return; g_fsBuf = nb; g_fsCap = c; }
    memcpy(g_fsBuf + g_fsLen, p, n); g_fsLen += n;
}
static void Fs_Close(void) { if (g_fsOpen) { uint32_t l = (uint32_t)(g_fsLen - g_fsRecStart - 12); memcpy(g_fsBuf + g_fsRecStart + 8, &l, 4); g_fsOpen = false; } }
static bool Fs_OpenRecord(uint32_t type, uint32_t ver) { Fs_Close(); g_fsRecStart = g_fsLen; uint32_t h[3] = { type, ver, 0 }; Fs_Put(h, 12); g_fsOpen = true; return true; }
static bool Fs_WriteRecordData(const void *b, uint32_t n) { if (!g_fsOpen) return false; Fs_Put(b, n); return true; }
static bool Fs_GetNextRecordInfo(uint32_t *type, uint32_t *ver, uint32_t *len)
{
    if (g_fsRecEnd > g_fsPos) g_fsPos = g_fsRecEnd;   /* (the rest of the last record skipped) */
    if (g_fsPos + 12 > g_fsLen) return false;
    uint32_t h[3]; memcpy(h, g_fsBuf + g_fsPos, 12); g_fsPos += 12;
    if (g_fsPos + h[2] > g_fsLen) return false;
    *type = h[0]; *ver = h[1]; *len = h[2]; g_fsRecEnd = g_fsPos + h[2]; return true;
}
static uint32_t Fs_ReadRecordData(void *b, uint32_t n) { if (g_fsPos + n > g_fsRecEnd) n = (uint32_t)(g_fsRecEnd - g_fsPos); memcpy(b, g_fsBuf + g_fsPos, n); g_fsPos += n; return n; }
static bool Fs_ResolveRefID(uint32_t id, uint32_t *out) { *out = id; return true; }   /* (same load order assumed) */
static bool Cy_SavePath(const char *name, char *out, size_t n)
{
    if (!name || !*name) return false;
    char base[MAX_PATH]; snprintf(base, sizeof base, "%s", name);
    char *dot = strrchr(base, '.'); if (dot && (!_stricmp(dot, ".fos") || !_stricmp(dot, ".nvse"))) *dot = 0;
    if (strchr(base, '\\') || strchr(base, '/') || strchr(base, ':')) { snprintf(out, n, "%s.fnvr", base); return true; }
    char docs[MAX_PATH];
    if (FAILED(SHGetFolderPathA(NULL, CSIDL_PERSONAL, NULL, 0, docs))) return false;
    snprintf(out, n, "%s\\My Games\\FalloutNV\\Saves\\%s.fnvr", docs, base); return true;
}
static void Cy_SaveCb(void *r);
static void Cy_LoadCb(void *r);
static NVSESerializationInterface g_fser;
static void Cy_SaveFile(const char *name)
{
    char path[MAX_PATH]; if (!g_cyOnIni || !Cy_SavePath(name, path, sizeof path)) return;
    NVSESerializationInterface *real = g_ser; memset(&g_fser, 0, sizeof g_fser);
    g_fser.OpenRecord = Fs_OpenRecord; g_fser.WriteRecordData = Fs_WriteRecordData; g_fser.ResolveRefID = Fs_ResolveRefID;
    g_fsLen = 0; g_fsOpen = false; Fs_Put("FNVRCS1", 8);
    g_ser = &g_fser; Cy_SaveCb(NULL); Fs_Close(); g_ser = real;
    FILE *f = fopen(path, "wb"); if (!f) { Log("Cyberware: couldn't write %s", path); return; }
    fwrite(g_fsBuf, 1, g_fsLen, f); fclose(f);
    Log("Cyberware: kept in %s (%u bytes)", path, (unsigned)g_fsLen);
}
static void Cy_LoadFile(const char *name)
{
    char path[MAX_PATH]; if (!Cy_SavePath(name, path, sizeof path)) return;
    FILE *f = fopen(path, "rb"); if (!f) { Log("Cyberware: no %s - nothing kept for this save", path); return; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    if (sz < 8 || sz > 16 * 1024 * 1024) { fclose(f); return; }
    g_fsLen = 0; g_fsOpen = false; if (g_fsCap < (size_t)sz) { unsigned char *nb = (unsigned char *)realloc(g_fsBuf, (size_t)sz); if (!nb) { fclose(f); return; } g_fsBuf = nb; g_fsCap = (size_t)sz; }
    g_fsLen = fread(g_fsBuf, 1, (size_t)sz, f); fclose(f);
    if (g_fsLen < 8 || memcmp(g_fsBuf, "FNVRCS1", 8)) { Log("Cyberware: %s isn't FNVR's - skipped", path); return; }
    NVSESerializationInterface *real = g_ser; memset(&g_fser, 0, sizeof g_fser);
    g_fser.GetNextRecordInfo = Fs_GetNextRecordInfo; g_fser.ReadRecordData = Fs_ReadRecordData; g_fser.ResolveRefID = Fs_ResolveRefID;
    g_fsPos = 8; g_fsRecEnd = 8;
    g_ser = &g_fser; Cy_LoadCb(NULL); g_ser = real;
    Log("Cyberware: read back from %s", path);
}
/* (FNVR's NVSE messages) */
static void Cy_OnSaveMsg(const char *name) { Cy_SaveFile(name); }
static void Cy_OnPreLoadMsg(const char *name) { snprintf(g_cySaveName, sizeof g_cySaveName, "%s", name ? name : ""); g_cyGotRec = false; }
static void Cy_OnPostLoadMsg(void) { if (!g_cyGotRec && g_cySaveName[0]) Cy_LoadFile(g_cySaveName); }
static void Cy_SaveCb(void *r)
{
    (void)r;
    if (!g_ser || !g_ser->OpenRecord(CY_REC, 1)) return;
    int32_t n = g_cyN, t = g_cyTempN + g_cyCoTempN;
    g_ser->WriteRecordData(&n, 4);
    if (n) g_ser->WriteRecordData(g_cyInst, (uint32_t)(sizeof(CyInst) * (size_t)n));
    g_ser->WriteRecordData(&t, 4);
    if (g_cyTempN) g_ser->WriteRecordData(g_cyTemp, (uint32_t)(sizeof(CySavedMod) * (size_t)g_cyTempN));
    if (g_cyCoTempN) g_ser->WriteRecordData(g_cyCoTemp, (uint32_t)(sizeof(CySavedMod) * (size_t)g_cyCoTempN));
    Log("Cyberware: saved %d implants with the game%s", n, t ? " (a boost was on)" : "");
    Ce_Save();
}
static void Cy_LoadCb(void *r)
{
    (void)r;
    Cy_Reset("loading a game");
    uint32_t type, ver, len;
    while (g_ser && g_ser->GetNextRecordInfo(&type, &ver, &len)) {
        if (type == CE_REC) { Ce_Load(ver); continue; }
        if (type != CY_REC || ver != 1) continue;
        g_cyGotRec = true;
        int32_t n = 0, t = 0;
        if (g_ser->ReadRecordData(&n, 4) != 4 || n < 0 || n > CY_MAXINST) break;
        if (n && g_ser->ReadRecordData(g_cyInst, (uint32_t)(sizeof(CyInst) * (size_t)n)) != sizeof(CyInst) * (size_t)n) { n = 0; break; }
        g_cyN = n;
        for (int i = 0; i < g_cyN; i++) { g_cyInst[i].id[23] = 0; if (g_cyInst[i].n < 0 || g_cyInst[i].n > CY_MAXMOD) g_cyInst[i].n = 0; for (int k = 0; k < CY_MAXMOD; k++) g_cyInst[i].m[k].av[19] = 0; }
        if (g_ser->ReadRecordData(&t, 4) == 4 && t > 0 && t <= 12 && g_ser->ReadRecordData(g_cyRevert, (uint32_t)(sizeof(CySavedMod) * (size_t)t)) == sizeof(CySavedMod) * (size_t)t) {
            for (int i = 0; i < t; i++) g_cyRevert[i].av[19] = 0;
            g_cyRevertN = t;
        }
    }
    Log("Cyberware: loaded %d implants with the game", g_cyN);
    g_cyFixStats = g_cyN > 0;
}
/* ===== Mantis blades drawn on your forearms (2.18.19): the Blender models (Data\NVSE\Plugins\FNVR\ArmBlades.bin) and their
   deploy animation, drawn into the hands' pass. Blade colour and finish (shiny / matte) from the cyberware screen. ===== */
typedef struct { uint8_t grp, cls; float col[4], metal, rough, em[3]; int nv, ni; float *pos, *nrm; uint16_t *idx; } MbMesh;
typedef struct { char name[17]; int nFr; float *fr; int nm; MbMesh *m; } MbSet;
static MbSet g_mbSet[8]; static int g_mblN = 0; static bool g_mbTried = false;
static bool g_mbMatte = false;   /* INI [Cyberware] bBladeMatte */
static float g_mbHue = 220.0f, g_mbSat = 0.09f, g_mbVal = 0.68f;   /* the blade colour: colour wheel (hue, saturation) + lighter/darker - INI fBladeHue, fBladeSat, fBladeVal */
static bool g_cyLook = false;    /* the cyberware screen's blade-look picker is open */
static void MB_Hsv(float h, float s, float v, float *rgb)
{
    h = fmodf(h, 360.0f); if (h < 0) h += 360.0f; float c = v * s, x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f)), m = v - c, r = 0, g = 0, b = 0;
    if (h < 60) { r = c; g = x; } else if (h < 120) { r = x; g = c; } else if (h < 180) { g = c; b = x; } else if (h < 240) { g = x; b = c; } else if (h < 300) { r = x; b = c; } else { r = c; b = x; }
    rgb[0] = r + m; rgb[1] = g + m; rgb[2] = b + m;
}
static COLORREF MB_Ref(float h, float s, float v) { float c[3]; MB_Hsv(h, s, v, c); return RGB((int)(c[0] * 255.0f + 0.5f), (int)(c[1] * 255.0f + 0.5f), (int)(c[2] * 255.0f + 0.5f)); }
static float g_mbFwdM = 0.0f, g_mbUpM = 0.0f, g_mbSideM = 0.0f;   /* INI [Cyberware] fBladeForward / fBladeUp / fBladeSide (metres) */
static float g_mbT[2] = { 0, 0 };            /* how far each hand's blade is out (0 in, 1 out) */
static int   g_mbSetH[2] = { -1, -1 };       /* which model each hand shows */
static bool  g_mbDraw[2];                    /* drawn this frame */
static char *g_mbBone[2];                    /* the drawn hand bone it rides on */
static float g_mbL[2][4][3];                 /* origin and model X/Y/Z in the bone's own axes (game units) */
static char *g_mbCam = NULL;
static struct { int set; float t; float B[4][3]; } g_mbNpc[16]; static int g_mbNpcN = 0;   /* (characters' blades this frame, in the world) */
static float *g_mbVtx = NULL; static int g_mbVtxCap = 0;

static void MB_Load(void)
{
    if (g_mbTried) return; g_mbTried = true;
    char path[MAX_PATH]; snprintf(path, sizeof path, "%sFNVR\\ArmBlades.bin", g_pluginDir);
    FILE *f = fopen(path, "rb");
    if (!f) { Log("Mantis blades: %s isn't there - blades aren't drawn (their hits still work)", path); return; }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    unsigned char *b = sz > 16 && sz < 64 * 1024 * 1024 ? (unsigned char *)malloc((size_t)sz) : NULL;
    if (!b || fread(b, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); free(b); Log("Mantis blades: couldn't read %s", path); return; }
    fclose(f);
    size_t o = 0, n = (size_t)sz; bool bad = false;
    #define MB_NEED(k) do { if (o + (size_t)(k) > n) { bad = true; goto done; } } while (0)
    MB_NEED(12); if (memcmp(b, "FNVRBLD1", 8)) { bad = true; goto done; } o = 8;
    uint32_t ns; memcpy(&ns, b + o, 4); o += 4; if (ns > 8) ns = 8;
    for (uint32_t s = 0; s < ns; s++) {
        MbSet *S = &g_mbSet[s]; memset(S, 0, sizeof *S);
        MB_NEED(20); memcpy(S->name, b + o, 16); S->name[16] = 0; o += 16;
        uint32_t nf; memcpy(&nf, b + o, 4); o += 4; if (nf < 2 || nf > 1000) { bad = true; goto done; }
        MB_NEED(3 * nf * 48); S->nFr = (int)nf; S->fr = (float *)malloc(3 * nf * 48); memcpy(S->fr, b + o, 3 * nf * 48); o += 3 * nf * 48;
        MB_NEED(4); uint32_t nm; memcpy(&nm, b + o, 4); o += 4; if (nm > 64) { bad = true; goto done; }
        S->m = (MbMesh *)calloc(nm, sizeof(MbMesh)); S->nm = (int)nm;
        for (uint32_t k = 0; k < nm; k++) {
            MbMesh *M = &S->m[k]; MB_NEED(56);
            M->grp = b[o]; M->cls = b[o + 1]; memcpy(M->col, b + o + 4, 16); memcpy(&M->metal, b + o + 20, 4); memcpy(&M->rough, b + o + 24, 4);
            memcpy(M->em, b + o + 28, 12); uint32_t nv, ni; memcpy(&nv, b + o + 40, 4); memcpy(&ni, b + o + 44, 4); o += 48;
            if (nv > 65535 || ni > 600000 || M->grp > 2) { bad = true; goto done; }
            MB_NEED((size_t)nv * 24 + (size_t)ni * 2);
            M->nv = (int)nv; M->ni = (int)ni;
            M->pos = (float *)malloc(nv * 12); memcpy(M->pos, b + o, nv * 12); o += nv * 12;
            M->nrm = (float *)malloc(nv * 12); memcpy(M->nrm, b + o, nv * 12); o += nv * 12;
            M->idx = (uint16_t *)malloc(ni * 2); memcpy(M->idx, b + o, ni * 2); o += ni * 2;
            for (uint32_t q = 0; q < ni; q++) if (M->idx[q] >= nv) M->idx[q] = 0;
            if ((int)nv > g_mbVtxCap) g_mbVtxCap = (int)nv;
        }
        g_mblN = (int)s + 1;
    }
done:
    #undef MB_NEED
    free(b);
    if (bad) { Log("Mantis blades: %s is damaged (stopped at byte %u of %u) - %d model(s) usable", path, (unsigned)o, (unsigned)n, g_mblN); }
    if (g_mbVtxCap) g_mbVtx = (float *)malloc((size_t)g_mbVtxCap * 24);
    if (!g_mbVtx) g_mblN = 0;
    Log("Mantis blades: %d blade model(s) loaded from ArmBlades.bin", g_mblN);
}
static int MB_Find(const char *nm) { for (int s = 0; s < g_mblN; s++) if (!strcmp(g_mbSet[s].name, nm)) return s; return -1; }

/* (render hook, each frame, after the arms are posed) which blades show, how far out, and where on the forearm */
static void MB_Prepare(char *cam, bool armsPosed)
{
    static double last = 0; double now = QpcMs(); float dt = last > 0 ? (float)((now - last) / 1000.0) : 0.0f; last = now;
    if (dt > 0.1f) dt = 0.1f;
    g_mbWantF = false; g_mbDraw[0] = g_mbDraw[1] = false; g_mbCam = cam; g_mbNpcWantF = false; g_mbNpcN = 0;
    if (!g_cyOn || !cam) { g_mbT[0] = g_mbT[1] = 0; return; }
    {   /* characters with mantis blades: out in a fight (the animation out of the arm), back in after */
        bool any = false; for (int i = 0; i < g_ceN && !any; i++) if (g_ce[i].bladeK) any = true;
        if (any) MB_Load();
        const float *Cp = (const float *)(cam + NIAV_WORLD_TRANSLATE);
        for (int i = 0; i < g_ceN && g_mblN; i++) {
            CEnemy *e = &g_ce[i]; if (!e->bladeK) continue;
            float rate = e->bladeOut ? 1.0f / 0.45f : -1.0f / 0.35f; e->bladeT += rate * dt; if (e->bladeT < 0) e->bladeT = 0; if (e->bladeT > 1) e->bladeT = 1;
            if (e->bladeT <= 0.001f || !e->bRoot) continue;
            {   /* (its 3D still the one the bones were found in - not unloaded or rebuilt since) */
                char *rf = Ce_Ref(e), *rs = rf ? *(char **)(rf + 0x64) : NULL, *root = rs && !IsBadReadPtr(rs, 0x18) ? *(char **)(rs + 0x14) : NULL;
                if (root != e->bRoot) continue; }
            for (int h = 0; h < 2 && g_mbNpcN < 16; h++) {
                char *H = e->bH[h], *F1 = e->bF1[h], *F0 = e->bF0[h];
                if (!H || !F1 || !F0 || IsBadReadPtr(H, 0xC0) || IsBadReadPtr(F1, 0xC0) || IsBadReadPtr(F0, 0xC0) || !AsNode(H)) continue;
                const float *Ph = (const float *)(H + NIAV_WORLD_TRANSLATE), *P1 = (const float *)(F1 + NIAV_WORLD_TRANSLATE), *P0 = (const float *)(F0 + NIAV_WORLD_TRANSLATE);
                float dc[3]; V3Sub(dc, Ph, Cp); if (V3Dot(dc, dc) > (60.0f * g_unitsPerMeter) * (60.0f * g_unitsPerMeter)) continue;   /* (near you only) */
                float fwd[3], th[3], up[3], rt[3]; V3Sub(fwd, P1, Ph); V3Sub(th, P0, Ph);
                float fl = V3Len(fwd); if (fl < 0.5f) continue; for (int k = 0; k < 3; k++) fwd[k] /= fl;
                float d = V3Dot(th, fwd); for (int k = 0; k < 3; k++) th[k] -= fwd[k] * d;
                float tl = V3Len(th); if (tl < 0.05f) continue; for (int k = 0; k < 3; k++) th[k] /= tl;
                /* the back of the hand: forward x thumb on the right hand, the other way on the left */
                up[0] = fwd[1] * th[2] - fwd[2] * th[1]; up[1] = fwd[2] * th[0] - fwd[0] * th[2]; up[2] = fwd[0] * th[1] - fwd[1] * th[0];
                if (!h) for (int k = 0; k < 3; k++) up[k] = -up[k];
                rt[0] = fwd[1] * up[2] - fwd[2] * up[1]; rt[1] = fwd[2] * up[0] - fwd[0] * up[2]; rt[2] = fwd[0] * up[1] - fwd[1] * up[0];
                float sc = *(const float *)(H + NIAV_WORLD_SCALE); if (!(sc > 0.0001f && sc < 100.0f)) sc = 1.0f;
                float u = g_unitsPerMeter * sc;
                int s = MB_Find(e->bladeK == 2 ? (h ? "Thermal_R" : "Thermal_L") : e->bladeK == 3 ? (h ? "Shock_R" : "Shock_L") : e->bladeK == 4 ? (h ? "Toxin_R" : "Toxin_L") : (h ? "Kinetic_R" : "Kinetic_L"));
                if (s < 0) s = 0;
                g_mbNpc[g_mbNpcN].set = s; g_mbNpc[g_mbNpcN].t = e->bladeT;
                for (int k = 0; k < 3; k++) { g_mbNpc[g_mbNpcN].B[0][k] = Ph[k]; g_mbNpc[g_mbNpcN].B[1][k] = rt[k] * u; g_mbNpc[g_mbNpcN].B[2][k] = fwd[k] * u; g_mbNpc[g_mbNpcN].B[3][k] = up[k] * u; }
                g_mbNpcN++;
            }
        }
        g_mbNpcWantF = g_mbNpcN > 0;
    }
    if (!armsPosed) { g_mbT[0] = g_mbT[1] = 0; return; }
    if (g_cyArmKindH[0] != 1 && g_cyArmKindH[1] != 1) { g_mbT[0] = g_mbT[1] = 0; return; }
    MB_Load(); if (!g_mblN) return;
    int wt = PlayerWeaponType(); bool fists = PlayerWeaponOut() && wt <= 0 && wt > -2;
    bool quiet = !g_menuCached && !g_pipOpen;
    for (int h = 0; h < 2; h++) {
        if (g_cyArmKindH[h] != 1) { g_mbT[h] = 0; continue; }
        static const char *kn[4] = { "Kinetic", "Thermal", "Shock", "Toxin" };
        int fx = g_cyArmFxH[h]; if (fx < 0 || fx > 3) fx = 0;
        char nm[24]; snprintf(nm, sizeof nm, "%s_%s", kn[fx], h ? "R" : "L");
        int s = MB_Find(nm); if (s < 0) s = MB_Find(h ? "Kinetic_R" : "Kinetic_L"); if (s < 0) s = 0;
        g_mbSetH[h] = s;
        bool out = fists && quiet && g_handWOk[h] && !g_holding[h];
        float rate = out ? 1.0f / 0.45f : -1.0f / 0.35f;
        g_mbT[h] += rate * dt; if (g_mbT[h] < 0) g_mbT[h] = 0; if (g_mbT[h] > 1) g_mbT[h] = 1;
        if (g_mbT[h] <= 0.001f || !quiet) continue;
        char *hb = g_bones[h][B_HAND];
        if (!hb || IsBadReadPtr(hb, 0xC0) || !AsNode(hb)) continue;
        const float *R = (const float *)(hb + NIAV_WORLD_ROTATE);
        /* the forearm's axes in the world: forward = wrist to knuckles, up = the back of the hand */
        float fwd[3], up[3], rt[3];
        if (g_fingerDirOk[h]) memcpy(fwd, g_fingerDirW[h], 12); else for (int i = 0; i < 3; i++) fwd[i] = -g_handWR[h][i][2];
        if (g_palm[h].ok) for (int i = 0; i < 3; i++) up[i] = -(g_handWR[h][i][0] * g_palm[h].n[0] + g_handWR[h][i][1] * g_palm[h].n[1] + g_handWR[h][i][2] * g_palm[h].n[2]);
        else for (int i = 0; i < 3; i++) up[i] = g_handWR[h][i][1];
        float fl = V3Len(fwd); if (fl < 1e-4f) continue; for (int i = 0; i < 3; i++) fwd[i] /= fl;
        float d = V3Dot(up, fwd); for (int i = 0; i < 3; i++) up[i] -= fwd[i] * d;
        float ul = V3Len(up); if (ul < 1e-4f) continue; for (int i = 0; i < 3; i++) up[i] /= ul;
        rt[0] = fwd[1] * up[2] - fwd[2] * up[1]; rt[1] = fwd[2] * up[0] - fwd[0] * up[2]; rt[2] = fwd[0] * up[1] - fwd[1] * up[0];   /* (X = Y x Z) */
        float sc = *(const float *)(hb + NIAV_WORLD_SCALE); if (!(sc > 0.0001f && sc < 1000.0f)) sc = 1.0f;
        float u = g_unitsPerMeter, off[3];
        for (int i = 0; i < 3; i++) off[i] = (fwd[i] * g_mbFwdM + up[i] * g_mbUpM + rt[i] * g_mbSideM * (h ? 1.0f : -1.0f)) * u;
        /* (kept in the bone's own axes, so each eye draws it where that eye's arm is drawn) */
        const float *ax[4] = { off, rt, fwd, up };
        for (int a = 0; a < 4; a++) for (int j = 0; j < 3; j++) {
            float v = R[0 * 3 + j] * ax[a][0] + R[1 * 3 + j] * ax[a][1] + R[2 * 3 + j] * ax[a][2];
            g_mbL[h][a][j] = a == 0 ? v / sc : v * u / sc;
        }
        g_mbBone[h] = hb; g_mbDraw[h] = true; g_mbWantF = true;
    }
}

static int MB_DrawBlade(IDirect3DDevice9 *dev, MbSet *S, float B[4][3], float tIn, bool npc)
{
    int drawn = 0; float e = tIn;
        /* the animation frame: eased, between two of the sampled frames */
    e = e * e * (3.0f - 2.0f * e);
        float fp = e * (float)(S->nFr - 1); int f0 = (int)fp; if (f0 >= S->nFr - 1) f0 = S->nFr - 2; float fw = fp - (float)f0;
        float G[3][12];
        for (int g = 0; g < 3; g++) { const float *a = S->fr + ((size_t)g * S->nFr + f0) * 12, *c = a + 12; for (int k = 0; k < 12; k++) G[g][k] = a[k] + (c[k] - a[k]) * fw; }
        for (int q = 0; q < S->nm; q++) {
            MbMesh *M = &S->m[q]; if (M->nv <= 0 || M->ni < 3) continue;
            const float *g = G[M->grp];
            float W[3][4];   /* model-to-world for this piece */
            for (int i = 0; i < 3; i++) {
                for (int c = 0; c < 3; c++) W[i][c] = B[1][i] * g[0 * 4 + c] + B[2][i] * g[1 * 4 + c] + B[3][i] * g[2 * 4 + c];
                W[i][3] = B[0][i] + B[1][i] * g[3] + B[2][i] * g[7] + B[3][i] * g[11];
            }
            float *o = g_mbVtx;
            for (int k = 0; k < M->nv; k++, o += 6) {
                const float *v = M->pos + k * 3, *nn = M->nrm + k * 3;
                for (int i = 0; i < 3; i++) { o[i] = W[i][0] * v[0] + W[i][1] * v[1] + W[i][2] * v[2] + W[i][3]; o[3 + i] = W[i][0] * nn[0] + W[i][1] * nn[1] + W[i][2] * nn[2]; }
            }
            /* its look: the blade's colour on the steel, the edge bright, the accents (thermal glow) as modelled */
            bool matte = g_mbMatte && !npc;   /* (characters' blades: plain shiny steel - your colour is yours) */
            float col[3] = { 0.6f, 0.62f, 0.66f }, em[3] = { 0, 0, 0 }, spec = matte ? 0.0f : 0.9f, pw = matte ? 4.0f : 48.0f;
            switch (M->cls) {
            case 0: if (npc) { col[0] = 0.62f; col[1] = 0.64f; col[2] = 0.68f; } else MB_Hsv(g_mbHue, g_mbSat, g_mbVal, col); break;
            case 1: col[0] = col[1] = 0.07f; col[2] = 0.08f; spec *= 0.5f; break;
            case 2: if (M->em[0] + M->em[1] + M->em[2] > 0.01f) { memcpy(col, M->col, 12); for (int i = 0; i < 3; i++) em[i] = fminf(M->col[i] * 0.85f, 1.0f); }
                    else { col[0] = 0.86f; col[1] = 0.88f; col[2] = 0.92f; spec = matte ? 0.15f : 1.0f; pw = matte ? 6.0f : 80.0f; } break;
            case 3: memcpy(col, M->col, 12); if (M->em[0] + M->em[1] + M->em[2] > 0.01f) for (int i = 0; i < 3; i++) em[i] = fminf(M->col[i] * 0.9f, 1.0f); break;
            default: col[0] = col[1] = 0.24f; col[2] = 0.26f; break;
            }
            D3DMATERIAL9 mt; memset(&mt, 0, sizeof mt);
            mt.Diffuse.r = col[0]; mt.Diffuse.g = col[1]; mt.Diffuse.b = col[2]; mt.Diffuse.a = 1.0f;
            mt.Ambient = mt.Diffuse; mt.Specular.r = mt.Specular.g = mt.Specular.b = spec; mt.Specular.a = 1.0f; mt.Power = pw;
            mt.Emissive.r = em[0]; mt.Emissive.g = em[1]; mt.Emissive.b = em[2];
            IDirect3DDevice9_SetMaterial(dev, &mt);
            if (SUCCEEDED(IDirect3DDevice9_DrawIndexedPrimitiveUP(dev, D3DPT_TRIANGLELIST, 0, (UINT)M->nv, (UINT)(M->ni / 3), M->idx, D3DFMT_INDEX16, g_mbVtx, 24))) drawn++;
        }
    return drawn;
}
/* (inside the game's drawing: your blades at the first draw of the hands' pass; characters' blades just before the hands' pass
   clears depth - the world's depth still there, so walls hide them) */
static void MB_Pass2(IDirect3DDevice9 *dev, bool npc);
static void MB_Pass(IDirect3DDevice9 *dev) { MB_Pass2(dev, false); }
static void MB_PassNpc(IDirect3DDevice9 *dev)   /* (Hook_DevClear: just before the hands' pass clears depth) */
{
    IDirect3DSurface9 *rt = NULL;
    if (FAILED(IDirect3DDevice9_GetRenderTarget(dev, 0, &rt)) || !rt) return;
    D3DSURFACE_DESC d; IDirect3DSurface9_GetDesc(rt, &d); IDirect3DSurface9_Release(rt);
    if (!(d.Width * 10 >= g_bbW * 9 && d.Height * 10 >= g_bbH * 9)) return;
    MB_Pass2(dev, true);
}
static void MB_Pass2(IDirect3DDevice9 *dev, bool npc)
{
    char *cam = g_mbCam;
    if (!cam || !g_mblN || IsBadReadPtr(cam, 0xF0)) return;
    D3DMATRIX P, Vw;
    if (FAILED(IDirect3DDevice9_GetTransform(dev, D3DTS_PROJECTION, &P)) || FAILED(IDirect3DDevice9_GetTransform(dev, D3DTS_VIEW, &Vw))) return;
    const float *Cp = (const float *)(cam + NIAV_WORLD_TRANSLATE);
    float t[3] = { Vw._41, Vw._42, Vw._43 };
    float Rv[3][3] = { { Vw._11, Vw._12, Vw._13 }, { Vw._21, Vw._22, Vw._23 }, { Vw._31, Vw._32, Vw._33 } };
    float Cv[3]; for (int j = 0; j < 3; j++) Cv[j] = -(t[0] * Rv[j][0] + t[1] * Rv[j][1] + t[2] * Rv[j][2]);
    float dc[3]; V3Sub(dc, Cv, Cp); float off = V3Len(dc);
    bool persp = fabsf(P._34 - 1.0f) < 0.02f && fabsf(P._44) < 0.02f && P._11 > 0.05f && P._22 > 0.05f && P._33 > 0.3f && P._33 < 2.0f && P._43 < 0.0f;
    float rowLen = sqrtf(Rv[0][0] * Rv[0][0] + Rv[0][1] * Rv[0][1] + Rv[0][2] * Rv[0][2]);
    bool relative = persp && fabsf(rowLen - 1.0f) < 0.05f && off > 8.0f && V3Len(Cv) < 3.0f;
    bool ok = persp && fabsf(rowLen - 1.0f) < 0.05f && (off <= 8.0f || relative);
    { static int lg[2] = { 0, 0 }; if (lg[npc] < 2) { lg[npc]++; Log("Mantis blades: drawing on %s forearms: %s%s", npc ? "characters'" : "your", ok ? "working" : "the game's camera doesn't match - not drawn", relative ? " (camera-centred)" : ""); } }
    if (!ok) return;
    static const D3DRENDERSTATETYPE rsList[] = { D3DRS_ZENABLE, D3DRS_ZWRITEENABLE, D3DRS_ZFUNC, D3DRS_ALPHABLENDENABLE, D3DRS_ALPHATESTENABLE,
        D3DRS_STENCILENABLE, D3DRS_SCISSORTESTENABLE, D3DRS_CULLMODE, D3DRS_LIGHTING, D3DRS_FOGENABLE, D3DRS_COLORWRITEENABLE,
        D3DRS_COLORWRITEENABLE1, D3DRS_COLORWRITEENABLE2, D3DRS_COLORWRITEENABLE3, D3DRS_CLIPPLANEENABLE, D3DRS_DEPTHBIAS,
        D3DRS_SLOPESCALEDEPTHBIAS, D3DRS_FILLMODE, D3DRS_VERTEXBLEND, D3DRS_INDEXEDVERTEXBLENDENABLE, D3DRS_CLIPPING, D3DRS_SRGBWRITEENABLE,
        D3DRS_SPECULARENABLE, D3DRS_LOCALVIEWER, D3DRS_NORMALIZENORMALS, D3DRS_AMBIENT, D3DRS_COLORVERTEX, D3DRS_DIFFUSEMATERIALSOURCE,
        D3DRS_SPECULARMATERIALSOURCE, D3DRS_AMBIENTMATERIALSOURCE, D3DRS_EMISSIVEMATERIALSOURCE, D3DRS_SHADEMODE, D3DRS_TEXTUREFACTOR };
    enum { NRS = sizeof rsList / sizeof rsList[0] };
    DWORD rsSave[NRS]; for (int i = 0; i < NRS; i++) IDirect3DDevice9_GetRenderState(dev, rsList[i], &rsSave[i]);
    static const D3DTEXTURESTAGESTATETYPE tsList[] = { D3DTSS_COLOROP, D3DTSS_COLORARG1, D3DTSS_COLORARG2, D3DTSS_ALPHAOP, D3DTSS_ALPHAARG1, D3DTSS_TEXCOORDINDEX, D3DTSS_TEXTURETRANSFORMFLAGS };
    enum { NTS = sizeof tsList / sizeof tsList[0] };
    DWORD ts0[NTS], ts1op = 0, ts1aop = 0; for (int i = 0; i < NTS; i++) IDirect3DDevice9_GetTextureStageState(dev, 0, tsList[i], &ts0[i]);
    IDirect3DDevice9_GetTextureStageState(dev, 1, D3DTSS_COLOROP, &ts1op); IDirect3DDevice9_GetTextureStageState(dev, 1, D3DTSS_ALPHAOP, &ts1aop);
    IDirect3DBaseTexture9 *tex0 = NULL; IDirect3DDevice9_GetTexture(dev, 0, &tex0);
    D3DLIGHT9 l0s, l1s; BOOL l0e = FALSE, l1e = FALSE, l2e = FALSE, l3e = FALSE; bool l0ok = SUCCEEDED(IDirect3DDevice9_GetLight(dev, 0, &l0s)), l1ok = SUCCEEDED(IDirect3DDevice9_GetLight(dev, 1, &l1s));
    IDirect3DDevice9_GetLightEnable(dev, 0, &l0e); IDirect3DDevice9_GetLightEnable(dev, 1, &l1e); IDirect3DDevice9_GetLightEnable(dev, 2, &l2e); IDirect3DDevice9_GetLightEnable(dev, 3, &l3e);
    D3DMATERIAL9 matSave; IDirect3DDevice9_GetMaterial(dev, &matSave);
    D3DMATRIX Wsave; IDirect3DDevice9_GetTransform(dev, D3DTS_WORLD, &Wsave);
    IDirect3DVertexShader9 *vsSave = NULL; IDirect3DDevice9_GetVertexShader(dev, &vsSave);
    IDirect3DPixelShader9 *psSave = NULL; IDirect3DDevice9_GetPixelShader(dev, &psSave);
    IDirect3DVertexDeclaration9 *declSave = NULL; IDirect3DDevice9_GetVertexDeclaration(dev, &declSave);
    DWORD fvfSave = 0; IDirect3DDevice9_GetFVF(dev, &fvfSave);
    IDirect3DVertexBuffer9 *vbSave = NULL; UINT vbOff = 0, vbStride = 0; IDirect3DDevice9_GetStreamSource(dev, 0, &vbSave, &vbOff, &vbStride);
    IDirect3DIndexBuffer9 *ibSave = NULL; IDirect3DDevice9_GetIndices(dev, &ibSave);

    D3DMATRIX I; memset(&I, 0, sizeof I); I._11 = I._22 = I._33 = I._44 = 1.0f;
    IDirect3DDevice9_SetTransform(dev, D3DTS_WORLD, &I);
    IDirect3DDevice9_SetVertexShader(dev, NULL); IDirect3DDevice9_SetPixelShader(dev, NULL);
    IDirect3DDevice9_SetFVF(dev, D3DFVF_XYZ | D3DFVF_NORMAL);
    IDirect3DDevice9_SetTexture(dev, 0, NULL);
    IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_COLOROP, D3DTOP_SELECTARG1); IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1); IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_TEXCOORDINDEX, 0); IDirect3DDevice9_SetTextureStageState(dev, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    IDirect3DDevice9_SetTextureStageState(dev, 1, D3DTSS_COLOROP, D3DTOP_DISABLE); IDirect3DDevice9_SetTextureStageState(dev, 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_ZENABLE, D3DZB_TRUE); IDirect3DDevice9_SetRenderState(dev, D3DRS_ZWRITEENABLE, TRUE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_ALPHABLENDENABLE, FALSE); IDirect3DDevice9_SetRenderState(dev, D3DRS_ALPHATESTENABLE, FALSE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_STENCILENABLE, FALSE); IDirect3DDevice9_SetRenderState(dev, D3DRS_SCISSORTESTENABLE, FALSE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_CULLMODE, D3DCULL_NONE); IDirect3DDevice9_SetRenderState(dev, D3DRS_FOGENABLE, FALSE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_COLORWRITEENABLE, 0xF);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_COLORWRITEENABLE1, 0); IDirect3DDevice9_SetRenderState(dev, D3DRS_COLORWRITEENABLE2, 0); IDirect3DDevice9_SetRenderState(dev, D3DRS_COLORWRITEENABLE3, 0);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_CLIPPLANEENABLE, 0); IDirect3DDevice9_SetRenderState(dev, D3DRS_DEPTHBIAS, 0); IDirect3DDevice9_SetRenderState(dev, D3DRS_SLOPESCALEDEPTHBIAS, 0);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_FILLMODE, D3DFILL_SOLID); IDirect3DDevice9_SetRenderState(dev, D3DRS_VERTEXBLEND, D3DVBF_DISABLE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE); IDirect3DDevice9_SetRenderState(dev, D3DRS_CLIPPING, TRUE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_SRGBWRITEENABLE, FALSE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_LIGHTING, TRUE); IDirect3DDevice9_SetRenderState(dev, D3DRS_NORMALIZENORMALS, TRUE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_SPECULARENABLE, g_mbMatte ? FALSE : TRUE); IDirect3DDevice9_SetRenderState(dev, D3DRS_LOCALVIEWER, TRUE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_AMBIENT, D3DCOLOR_XRGB(70, 72, 78)); IDirect3DDevice9_SetRenderState(dev, D3DRS_COLORVERTEX, FALSE);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL); IDirect3DDevice9_SetRenderState(dev, D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL); IDirect3DDevice9_SetRenderState(dev, D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
    IDirect3DDevice9_SetRenderState(dev, D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    /* a key light from above and over your shoulder, a soft fill from below */
    D3DLIGHT9 L; memset(&L, 0, sizeof L); L.Type = D3DLIGHT_DIRECTIONAL;
    const float *Cw = (const float *)(cam + NIAV_WORLD_ROTATE);
    float camF[3] = { Cw[0], Cw[3], Cw[6] };   /* (the camera's forward) */
    L.Direction.x = camF[0] * 0.55f; L.Direction.y = camF[1] * 0.55f; L.Direction.z = -0.85f;
    L.Diffuse.r = L.Diffuse.g = L.Diffuse.b = 0.95f; L.Specular.r = L.Specular.g = L.Specular.b = 1.0f;
    IDirect3DDevice9_SetLight(dev, 0, &L); IDirect3DDevice9_LightEnable(dev, 0, TRUE);
    D3DLIGHT9 L2 = L; L2.Direction.x = -camF[0] * 0.3f; L2.Direction.y = -camF[1] * 0.3f; L2.Direction.z = 0.7f;
    L2.Diffuse.r = 0.25f; L2.Diffuse.g = 0.27f; L2.Diffuse.b = 0.32f; L2.Specular.r = L2.Specular.g = L2.Specular.b = 0.0f;
    IDirect3DDevice9_SetLight(dev, 1, &L2); IDirect3DDevice9_LightEnable(dev, 1, TRUE);
    IDirect3DDevice9_LightEnable(dev, 2, FALSE); IDirect3DDevice9_LightEnable(dev, 3, FALSE);
    int drawn = 0;
    if (!npc) for (int h = 0; h < 2; h++) {
        if (!g_mbDraw[h]) continue;
        char *hb = g_mbBone[h]; if (!hb || IsBadReadPtr(hb, 0xC0) || hb != g_bones[h][B_HAND]) continue;
        MbSet *S = &g_mbSet[g_mbSetH[h] >= 0 && g_mbSetH[h] < g_mblN ? g_mbSetH[h] : 0];
        const float *R = (const float *)(hb + NIAV_WORLD_ROTATE), *T = (const float *)(hb + NIAV_WORLD_TRANSLATE);
        float sc = *(const float *)(hb + NIAV_WORLD_SCALE); if (!(sc > 0.0001f && sc < 1000.0f)) sc = 1.0f;
        float B[4][3];   /* origin, X, Y, Z in the world (X/Y/Z per model metre) */
        for (int a = 0; a < 4; a++) for (int i = 0; i < 3; i++) B[a][i] = sc * (R[i * 3] * g_mbL[h][a][0] + R[i * 3 + 1] * g_mbL[h][a][1] + R[i * 3 + 2] * g_mbL[h][a][2]);
        for (int i = 0; i < 3; i++) B[0][i] += T[i] - (relative ? Cp[i] : 0.0f);
        drawn += MB_DrawBlade(dev, S, B, g_mbT[h], false);
    }
    else for (int q = 0; q < g_mbNpcN; q++) {   /* (characters' blades: placed in the world by MB_Prepare) */
        float B[4][3]; memcpy(B, g_mbNpc[q].B, sizeof B);
        if (relative) for (int i = 0; i < 3; i++) B[0][i] -= Cp[i];
        drawn += MB_DrawBlade(dev, &g_mbSet[g_mbNpc[q].set], B, g_mbNpc[q].t, true);
    }
    /* put it all back for the game's own draw */
    for (int i = 0; i < NRS; i++) IDirect3DDevice9_SetRenderState(dev, rsList[i], rsSave[i]);
    for (int i = 0; i < NTS; i++) IDirect3DDevice9_SetTextureStageState(dev, 0, tsList[i], ts0[i]);
    IDirect3DDevice9_SetTextureStageState(dev, 1, D3DTSS_COLOROP, ts1op); IDirect3DDevice9_SetTextureStageState(dev, 1, D3DTSS_ALPHAOP, ts1aop);
    IDirect3DDevice9_SetTexture(dev, 0, tex0); if (tex0) IDirect3DBaseTexture9_Release(tex0);
    if (l0ok) IDirect3DDevice9_SetLight(dev, 0, &l0s); if (l1ok) IDirect3DDevice9_SetLight(dev, 1, &l1s);
    IDirect3DDevice9_LightEnable(dev, 0, l0e); IDirect3DDevice9_LightEnable(dev, 1, l1e); IDirect3DDevice9_LightEnable(dev, 2, l2e); IDirect3DDevice9_LightEnable(dev, 3, l3e);
    IDirect3DDevice9_SetMaterial(dev, &matSave);
    IDirect3DDevice9_SetTransform(dev, D3DTS_WORLD, &Wsave);
    IDirect3DDevice9_SetVertexShader(dev, vsSave); if (vsSave) IDirect3DVertexShader9_Release(vsSave);
    IDirect3DDevice9_SetPixelShader(dev, psSave); if (psSave) IDirect3DPixelShader9_Release(psSave);
    if (declSave) { IDirect3DDevice9_SetVertexDeclaration(dev, declSave); IDirect3DVertexDeclaration9_Release(declSave); }
    else IDirect3DDevice9_SetFVF(dev, fvfSave);
    IDirect3DDevice9_SetStreamSource(dev, 0, vbSave, vbOff, vbStride); if (vbSave) IDirect3DVertexBuffer9_Release(vbSave);
    IDirect3DDevice9_SetIndices(dev, ibSave); if (ibSave) IDirect3DIndexBuffer9_Release(ibSave);
    static int dl = 0; if (!npc && dl++ < 3) Log("Mantis blades: drawn (%d pieces, colour hue %.0f sat %.2f light %.2f, %s)", drawn, g_mbHue, g_mbSat, g_mbVal, g_mbMatte ? "matte" : "shiny");
}
static void MB_SaveIni(void)
{
    char b[32];
    snprintf(b, sizeof b, "%.1f", g_mbHue); WritePrivateProfileStringA("Cyberware", "fBladeHue", b, g_iniPath);
    snprintf(b, sizeof b, "%.3f", g_mbSat); WritePrivateProfileStringA("Cyberware", "fBladeSat", b, g_iniPath);
    snprintf(b, sizeof b, "%.3f", g_mbVal); WritePrivateProfileStringA("Cyberware", "fBladeVal", b, g_iniPath);
    WritePrivateProfileStringA("Cyberware", "bBladeMatte", g_mbMatte ? "1" : "0", g_iniPath);
}

static void Cy_NewGameCb(void *r) { (void)r; Cy_Reset("new game"); Log("Cyberware: new game - no implants"); }
static void Cyber_Init(NVSEInterface *nvse, PluginHandle h)
{
    g_cyNvse = nvse;
    srand((unsigned)GetTickCount() ^ (unsigned)GetCurrentProcessId());   /* (Chrome Overload's chance) */
    g_cyOnIni = GetPrivateProfileIntA("Cyberware", "bEnabled", 1, g_iniPath) != 0; g_cyOn = false;   /* (on once the add-on is found loaded) */
    g_cyAnywhere = GetPrivateProfileIntA("Cyberware", "bRipperdocAnywhere", 0, g_iniPath) != 0;
    g_cyEnemies = GetPrivateProfileIntA("Cyberware", "bChromedEnemies", 1, g_iniPath) != 0;
    { char b[32]; GetPrivateProfileStringA("Cyberware", "fBladeHue", "220", b, sizeof b, g_iniPath); g_mbHue = fmodf((float)atof(b), 360.0f); if (g_mbHue < 0) g_mbHue += 360.0f;
      GetPrivateProfileStringA("Cyberware", "fBladeSat", "0.09", b, sizeof b, g_iniPath); g_mbSat = fminf(fmaxf((float)atof(b), 0.0f), 1.0f);
      GetPrivateProfileStringA("Cyberware", "fBladeVal", "0.68", b, sizeof b, g_iniPath); g_mbVal = fminf(fmaxf((float)atof(b), 0.0f), 1.0f); }
    g_mbMatte = GetPrivateProfileIntA("Cyberware", "bBladeMatte", 0, g_iniPath) != 0;
    { char b[32]; GetPrivateProfileStringA("Cyberware", "fBladeForward", "0", b, sizeof b, g_iniPath); g_mbFwdM = (float)atof(b);
      GetPrivateProfileStringA("Cyberware", "fBladeUp", "0", b, sizeof b, g_iniPath); g_mbUpM = (float)atof(b);
      GetPrivateProfileStringA("Cyberware", "fBladeSide", "0", b, sizeof b, g_iniPath); g_mbSideM = (float)atof(b); }
    g_ceDualAxis = GetPrivateProfileIntA("Cyberware", "iDualMirrorAxis", 2, g_iniPath); if (g_ceDualAxis < 0 || g_ceDualAxis > 2) g_ceDualAxis = 2;
    g_ser = (NVSESerializationInterface *)nvse->QueryInterface(kInterface_Serialization);
    if (g_ser && g_ser->SetSaveCallback && g_ser->SetLoadCallback) {
        g_ser->SetSaveCallback(h, Cy_SaveCb); g_ser->SetLoadCallback(h, Cy_LoadCb);
        if (g_ser->SetNewGameCallback) g_ser->SetNewGameCallback(h, Cy_NewGameCb);
        Log("Cyberware: implants are kept with each save (xNVSE co-save v%u)", g_ser->version);
    } else Log("Cyberware: xNVSE's co-save isn't there - implants won't be kept with saves");
}

/* ---- the ripperdoc screen (on the FNVR settings panel) ---- */
#define CY_TEAL RGB(0, 226, 205)
#define CY_TEALD RGB(0, 110, 100)
#define CY_RED RGB(255, 58, 92)
#define CY_BG RGB(6, 10, 14)
#define CY_PANEL RGB(12, 22, 28)
#define CY_TXT RGB(206, 236, 232)
#define CY_DIM RGB(92, 130, 128)
static int g_cySlot = 0, g_cyItem = 0, g_cyCol = 0, g_cyBtn = 0, g_cyTop = 0;   /* column 0 slots, 1 implants, 2 buttons */
static int g_cyHoverKind = 0, g_cyHoverIdx = -1;
static char g_cyMsg[320]; static double g_cyMsgUntil = 0;
static bool g_cyFromDoc = false;
static int Cy_SlotItems(int slot, const CyImpl **out, int max)
{
    int n = 0; for (int i = 0; i < CY_NCAT && n < max; i++) if (g_cyCat[i].slot == slot) {
        if (Cy_ArmSide(g_cyCat[i].id) == 2 && Cy_InstIdx(g_cyCat[i].id) < 0) continue;   /* (the old pairs: sold one arm at a time now) */
        out[n++] = &g_cyCat[i]; }
    return n;
}
static void Cyber_Open(bool atDoc)
{
    if (!g_setOpen) Settings_Open();
    if (!g_setOpen) return;
    g_cyFromDoc = atDoc;
    g_setPage = SP_CYBER; g_setDirty = true; g_cyCol = 0; g_cyMsgUntil = 0;
    Cy_Refresh();
}
#define CY_LX0 24
#define CY_LX1 330
#define CY_RX0 350
#define CY_RX1 1000
#define CY_Y0 196
#define CY_SLH 64
#define CY_ITH 64
#define CY_DY0 590
#define CY_BTNY0 1090
#define CY_BTNY1 1160
#define CY_ROWS 5        /* implants shown at once - the arms have dozens: the list scrolls */
#define CY_LISTMAX 64
#define CY_MOREY0 (CY_Y0 + CY_ROWS * CY_ITH)
#define CY_MOREY1 (CY_MOREY0 + 56)
static bool Cy_IsBladeId(const char *id) { return !strncmp(id, "arm_", 4) && !strstr(id, "mech") && !strstr(id, "launch") && (strstr(id, "kinetic") || strstr(id, "thermal") || strstr(id, "shock") || strstr(id, "toxin") || strstr(id, "quickie")); }
#define CY_BLY0 1010
#define CY_BLY1 1070
static void Cy_Btn(int x0, int y0, int x1, int y1, const char *s, bool sel, bool enabled, COLORREF c)
{
    if (sel) Set_Fill(x0, y0, x1, y1, enabled ? c : CY_DIM);
    else { Set_Fill(x0, y0, x1, y0 + 3, enabled ? c : CY_DIM); Set_Fill(x0, y1 - 3, x1, y1, enabled ? c : CY_DIM); Set_Fill(x0, y0, x0 + 3, y1, enabled ? c : CY_DIM); Set_Fill(x1 - 3, y0, x1, y1, enabled ? c : CY_DIM); }
    Set_Text(g_setFontSmall, sel ? CY_BG : enabled ? c : CY_DIM, x0, y0, x1, y1, s, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
}
/* the blade-look picker (over the details panel): colour wheel, lighter/darker slider, shiny/matte */
#define LK_CX (CY_RX0 + 190)
#define LK_CY (CY_DY0 + 290)
#define LK_R 160
#define LK_X0 (CY_RX0 + 380)
#define LK_X1 (CY_RX1 - 24)
#define LK_SY0 (CY_DY0 + 290)
#define LK_SY1 (CY_DY0 + 350)
#define LK_FY0 (CY_DY0 + 420)
#define LK_FY1 (CY_DY0 + 480)
static void Cy_DrawLook(void)
{
    char t[64]; int mid = (CY_RX0 + CY_RX1) / 2;
    Set_Fill(CY_RX0, CY_DY0, CY_RX1, CY_BTNY1 + 20, CY_PANEL);
    Set_Fill(CY_RX0, CY_DY0, CY_RX1, CY_DY0 + 4, CY_TEAL);
    Set_Text(g_setFont, CY_TEAL, CY_RX0 + 22, CY_DY0 + 16, CY_RX1 - 20, CY_DY0 + 66, "BLADE LOOK", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    Set_Text(g_setFontSmall, CY_DIM, CY_RX0 + 22, CY_DY0 + 66, CY_RX1 - 20, CY_DY0 + 100, "point + hold the trigger on the wheel or the slider", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    /* the wheel: round the edge is the colour, toward the middle it fades to grey */
    for (int y = -LK_R; y < LK_R; y += 8) for (int x = -LK_R; x < LK_R; x += 8) {
        float fx = x + 4.0f, fy = y + 4.0f, d = sqrtf(fx * fx + fy * fy); if (d > LK_R) continue;
        float hue = atan2f(-fy, fx) * 57.29578f; Set_Fill(LK_CX + x, LK_CY + y, LK_CX + x + 8, LK_CY + y + 8, MB_Ref(hue, d / LK_R, g_mbVal > 0.25f ? g_mbVal : 0.25f));
    }
    {   float a = g_mbHue / 57.29578f; int mx = LK_CX + (int)(cosf(a) * g_mbSat * LK_R), my = LK_CY - (int)(sinf(a) * g_mbSat * LK_R);
        Set_Fill(mx - 11, my - 11, mx + 11, my + 11, RGB(255, 255, 255)); Set_Fill(mx - 7, my - 7, mx + 7, my + 7, MB_Ref(g_mbHue, g_mbSat, g_mbVal)); }
    /* preview */
    Set_Text(g_setFontSmall, CY_TXT, LK_X0, CY_DY0 + 120, LK_X1, CY_DY0 + 150, "BLADE", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    Set_Fill(LK_X0, CY_DY0 + 156, LK_X1, CY_DY0 + 230, MB_Ref(g_mbHue, g_mbSat, g_mbVal));
    if (!g_mbMatte) Set_Fill(LK_X0 + 20, CY_DY0 + 168, LK_X1 - 60, CY_DY0 + 178, RGB(235, 240, 245));   /* (a glint when shiny) */
    /* lighter / darker */
    Set_Text(g_setFontSmall, CY_TXT, LK_X0, LK_SY0 - 40, LK_X1, LK_SY0 - 6, "DARK", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    Set_Text(g_setFontSmall, CY_TXT, LK_X0, LK_SY0 - 40, LK_X1, LK_SY0 - 6, "LIGHT", DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
    for (int x = LK_X0; x < LK_X1; x += 6) Set_Fill(x, LK_SY0, x + 6 < LK_X1 ? x + 6 : LK_X1, LK_SY1, MB_Ref(g_mbHue, g_mbSat, (float)(x - LK_X0) / (float)(LK_X1 - LK_X0)));
    {   int sx = LK_X0 + (int)(g_mbVal * (LK_X1 - LK_X0)); bool hv = g_cyHoverKind == 7;
        Set_Fill(sx - 6, LK_SY0 - 8, sx + 6, LK_SY1 + 8, hv ? CY_TEAL : RGB(255, 255, 255)); }
    /* finish */
    int fm = (LK_X0 + LK_X1) / 2;
    Cy_Btn(LK_X0, LK_FY0, fm - 6, LK_FY1, "SHINY", !g_mbMatte || (g_cyHoverKind == 8 && g_cyHoverIdx == 0), true, CY_TEAL);
    Cy_Btn(fm + 6, LK_FY0, LK_X1, LK_FY1, "MATTE", g_mbMatte || (g_cyHoverKind == 8 && g_cyHoverIdx == 1), true, CY_TEAL);
    snprintf(t, sizeof t, "%d%% LIGHT", (int)(g_mbVal * 100.0f + 0.5f));
    Set_Text(g_setFontSmall, CY_DIM, LK_X0, LK_SY1 + 10, LK_X1, LK_SY1 + 44, t, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    Cy_Btn(CY_RX0 + 22, CY_BTNY0, CY_RX1 - 22, CY_BTNY1, "DONE", g_cyHoverKind == 3, true, CY_TEAL);
    (void)mid;
}
static void Cy_Draw(void)
{
    char t[200];
    const bool doc = Cy_CanInstallHere();
    Set_Fill(0, 0, SET_W, SET_H, CY_BG);
    for (int y = 0; y < SET_H; y += 6) Set_Fill(0, y, SET_W, y + 1, RGB(9, 15, 20));   /* scan lines */
    Set_Fill(0, 0, SET_W, 4, CY_TEAL); Set_Fill(0, SET_H - 4, SET_W, SET_H, CY_TEAL);
    Set_Fill(0, 0, 4, SET_H, CY_TEAL); Set_Fill(SET_W - 4, 0, SET_W, SET_H, CY_TEAL);
    Set_Fill(24, 26, 34, 104, CY_RED);
    Set_Text(g_setFontBig, CY_TEAL, 48, 18, SET_W - 40, 82, doc ? "RIPPERDOC" : "CYBERWARE", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    Set_Text(g_setFontSmall, CY_DIM, 50, 76, SET_W - 40, 112, !g_cyAddon ? "THE CYBERWARE ADD-ON (FNVVRMC - CYBERWARE.ESP) ISN'T LOADED" : !g_cyOn ? "CYBERWARE IS SWITCHED OFF (SETTINGS > ADVANCED)" : g_cyAtDoc ? "HUNTER  //  NEW VEGAS MEDICAL CLINIC" : g_cyAnywhere ? "RIPPERDOC ANYWHERE (TESTING) IS ON" : "VIEW ONLY  //  INSTALL AT A RIPPERDOC (OR TURN ON RIPPERDOC ANYWHERE)", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    int caps = g_cyCapsShown; snprintf(t, sizeof t, "%d CAPS", caps);
    Set_Text(g_setFont, CY_TXT, 40, 22, SET_W - 40, 80, t, DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
    /* capacity */
    int cap = g_cyCapShown, used = Cy_LoadUsed();
    snprintf(t, sizeof t, used > cap ? "OVER CAPACITY  %d / %d" : "BODY CAPACITY  %d / %d", used, cap);
    Set_Text(g_setFontSmall, used > cap ? CY_RED : CY_TXT, 40, 120, 520, 156, t, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
    int bx0 = 470, bx1 = SET_W - 40, by0 = 128, by1 = 148, fill = cap > 0 ? bx0 + (bx1 - bx0) * (used > cap ? cap : used) / cap : bx0;
    Set_Fill(bx0, by0, bx1, by1, RGB(20, 40, 44)); Set_Fill(bx0, by0, fill, by1, used * 10 > cap * 9 ? CY_RED : CY_TEAL);

    Set_Fill(24, 172, SET_W - 24, 175, CY_TEALD);
    /* slots */
    for (int s = 0; s < CY_NSLOT; s++) {
        int y0 = CY_Y0 + s * CY_SLH, y1 = y0 + CY_SLH - 8;
        bool sel = s == g_cySlot, foc = sel && g_cyCol == 0, hov = g_cyHoverKind == 1 && g_cyHoverIdx == s;
        if (sel) Set_Fill(CY_LX0, y0, CY_LX1, y1, foc ? CY_TEAL : RGB(18, 50, 54));
        else if (hov) Set_Fill(CY_LX0, y0, CY_LX1, y1, RGB(14, 34, 38));
        Set_Fill(CY_LX0, y0, CY_LX0 + 5, y1, Cy_SlotUsed(s) ? CY_RED : CY_TEALD);
        Set_Text(g_setFontSmall, foc ? CY_BG : CY_TXT, CY_LX0 + 18, y0, CY_LX1 - 70, y1, g_cySlotName[s], DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        snprintf(t, sizeof t, "%d/%d", Cy_SlotUsed(s), g_cySlotMax[s]);
        Set_Text(g_setFontSmall, foc ? CY_BG : CY_DIM, CY_LX1 - 80, y0, CY_LX1 - 10, y1, t, DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
    }
    /* implants for the slot */
    const CyImpl *it[CY_LISTMAX]; int ni = Cy_SlotItems(g_cySlot, it, CY_LISTMAX);
    if (g_cyItem >= ni) g_cyItem = ni - 1; if (g_cyItem < 0) g_cyItem = 0;
    if (g_cyItem < g_cyTop) g_cyTop = g_cyItem;   /* (the list scrolls to keep the picked one in view) */
    if (g_cyItem >= g_cyTop + CY_ROWS) g_cyTop = g_cyItem - CY_ROWS + 1;
    if (g_cyTop > ni - CY_ROWS) g_cyTop = ni - CY_ROWS; if (g_cyTop < 0) g_cyTop = 0;
    if (ni > CY_ROWS) {   /* more than fit: where you are in the list, and PREV / NEXT to page through it */
        int my0 = CY_MOREY0, my1 = CY_MOREY1 - 8, mid = (CY_RX0 + CY_RX1) / 2;
        bool hp = g_cyHoverKind == 4 && g_cyHoverIdx == 0, hn = g_cyHoverKind == 4 && g_cyHoverIdx == 1;
        Set_Fill(CY_RX0, my0, mid - 4, my1, hp ? RGB(18, 50, 54) : CY_PANEL); Set_Fill(mid + 4, my0, CY_RX1, my1, hn ? RGB(18, 50, 54) : CY_PANEL);
        Set_Text(g_setFontSmall, g_cyTop > 0 ? CY_TEAL : CY_DIM, CY_RX0 + 20, my0, mid - 20, my1, "<  PREVIOUS", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Text(g_setFontSmall, g_cyTop + CY_ROWS < ni ? CY_TEAL : CY_DIM, mid + 20, my0, CY_RX1 - 20, my1, "NEXT  >", DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
        snprintf(t, sizeof t, "%d-%d OF %d", g_cyTop + 1, g_cyTop + CY_ROWS, ni);
        Set_Text(g_setFontSmall, CY_DIM, CY_RX0, my0, CY_RX1, my1, t, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    }
    for (int i = g_cyTop; i < ni && i < g_cyTop + CY_ROWS; i++) {
        int y0 = CY_Y0 + (i - g_cyTop) * CY_ITH, y1 = y0 + CY_ITH - 8;
        bool sel = i == g_cyItem, foc = sel && g_cyCol == 1, hov = g_cyHoverKind == 2 && g_cyHoverIdx == i, inst = Cy_InstIdx(it[i]->id) >= 0;
        Set_Fill(CY_RX0, y0, CY_RX1, y1, foc ? CY_TEAL : sel ? RGB(18, 50, 54) : hov ? RGB(14, 34, 38) : CY_PANEL);
        Set_Text(g_setFont, foc ? CY_BG : CY_TXT, CY_RX0 + 20, y0, CY_RX1 - 170, y1, it[i]->name, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        if (inst) snprintf(t, sizeof t, "INSTALLED"); else snprintf(t, sizeof t, "%d C", Cy_Price(it[i]));
        Set_Text(g_setFontSmall, foc ? CY_BG : inst ? CY_RED : (caps >= Cy_Price(it[i]) ? CY_TEAL : CY_DIM), CY_RX1 - 170, y0, CY_RX1 - 20, y1, t, DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
    }
    /* details */
    if (ni) {
        const CyImpl *c = it[g_cyItem]; int ii = Cy_InstIdx(c->id); bool inst = ii >= 0;
        Set_Fill(CY_RX0, CY_DY0, CY_RX1, CY_BTNY1 + 20, CY_PANEL);
        Set_Fill(CY_RX0, CY_DY0, CY_RX1, CY_DY0 + 4, inst ? CY_RED : CY_TEAL);
        Set_Text(g_setFont, CY_TEAL, CY_RX0 + 22, CY_DY0 + 16, CY_RX1 - 20, CY_DY0 + 66, c->name, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
        snprintf(t, sizeof t, "%s  //  CAPACITY %d  //  %d CAPS%s", g_cySlotName[c->slot], c->load, Cy_Price(c), Cy_Price(c) != c->price ? " (HUNTER: HALF PRICE)" : "");
        Set_Text(g_setFontSmall, CY_DIM, CY_RX0 + 22, CY_DY0 + 66, CY_RX1 - 20, CY_DY0 + 100, t, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Text(g_setFontSmall, CY_TXT, CY_RX0 + 22, CY_DY0 + 112, CY_RX1 - 22, CY_DY0 + 300, c->desc, DT_LEFT | DT_WORDBREAK);
        int ey = CY_DY0 + 310;
        for (int k = 0; k < CY_MAXMOD && c->mod[k].av; k++, ey += 40) {
            snprintf(t, sizeof t, "%+d  %s", c->mod[k].amt, c->mod[k].av);
            Set_Fill(CY_RX0 + 22, ey + 14, CY_RX0 + 34, ey + 26, CY_TEAL);
            Set_Text(g_setFontSmall, CY_TXT, CY_RX0 + 48, ey, CY_RX1 - 20, ey + 40, t, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        }
        if (c->special) {
            const char *sp = c->special == CYS_HEART ? "AUTOMATIC: saves you below 15% health" : c->special == CYS_NOFALL ? "ALWAYS ON: no fall damage" :
                             c->special == CYS_DJUMP ? "ALWAYS ON: jump again in mid-air" : c->special == CYS_DASH ? "HOLD RIGHT GRIP + JUMP: dash (20 AP)" : c->special == CYS_RAM ? "ALWAYS ON: each kill -1 s ability cooldown" : c->special == CYS_BLOOD ? "ALWAYS ON: melee / unarmed hits heal 3%" : c->special == CYS_HACK ? "QUICKHACKS: scan with Cyber Eyes, right trigger uploads" : c->special == CYS_EYES ? "HOLD LEFT GRIP + LEFT TRIGGER: scan" : "ACTIVE ABILITY: squeeze both grips twice";
            Set_Fill(CY_RX0 + 22, ey + 14, CY_RX0 + 34, ey + 26, CY_RED);
            Set_Text(g_setFontSmall, CY_RED, CY_RX0 + 48, ey, CY_RX1 - 20, ey + 40, sp, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        }
        int mid = (CY_RX0 + CY_RX1) / 2;
        if (Cy_IsBladeId(c->id)) {   /* (2.18.19) the blades' look - for every blade you have, any time */
            Cy_Btn(CY_RX0 + 22, CY_BLY0, mid - 10, CY_BLY1, "BLADE COLOUR...", g_cyHoverKind == 5 && g_cyHoverIdx == 0, true, CY_TEAL);
            Set_Fill(mid - 52, CY_BLY0 + 14, mid - 22, CY_BLY1 - 14, MB_Ref(g_mbHue, g_mbSat, g_mbVal));
            snprintf(t, sizeof t, "FINISH:  %s", g_mbMatte ? "MATTE" : "SHINY");
            Cy_Btn(mid + 10, CY_BLY0, CY_RX1 - 22, CY_BLY1, t, g_cyHoverKind == 5 && g_cyHoverIdx == 1, true, CY_TEAL);
        }
        snprintf(t, sizeof t, "INSTALL  %d C", Cy_Price(c));
        Cy_Btn(CY_RX0 + 22, CY_BTNY0, mid - 10, CY_BTNY1, t, (g_cyCol == 2 && g_cyBtn == 0) || (g_cyHoverKind == 3 && g_cyHoverIdx == 0), doc && !inst, CY_TEAL);
        { int ii = Cy_InstIdx(c->id); snprintf(t, sizeof t, "REMOVE  +%d C", ii >= 0 ? Cy_Paid(&g_cyInst[ii], c) : Cy_Price(c)); }
        Cy_Btn(mid + 10, CY_BTNY0, CY_RX1 - 22, CY_BTNY1, t, (g_cyCol == 2 && g_cyBtn == 1) || (g_cyHoverKind == 3 && g_cyHoverIdx == 1), doc && inst, CY_RED);
        if (g_cyLook && Cy_IsBladeId(c->id)) Cy_DrawLook();
    }
    /* message line + help */
    if (QpcMs() < g_cyMsgUntil) Set_Text(g_setFont, CY_RED, 30, 900, CY_LX1 + 4, 1180, g_cyMsg, DT_LEFT | DT_WORDBREAK);
    else {   /* chrome perks */
        int filled = 0, total = 0; for (int sl = 0; sl < CY_NSLOT; sl++) { int u = Cy_SlotUsed(sl); filled += u < g_cySlotMax[sl] ? u : g_cySlotMax[sl]; total += g_cySlotMax[sl]; }
        bool over = used > cap, endOk = g_cyEnd >= CY_PERK_END;
        char coTxt[96]; snprintf(coTxt, sizeof coTxt, "%d%% over: %d%% per kill, 2%% per hit", Cy_OverPct(), Cy_OverPct());
        Set_Text(g_setFontSmall, CY_TEAL, 30, 912, CY_LX1, 946, endOk ? "CHROME PERKS" : "CHROME PERKS: NEED END 10", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Fill(30, 950, 42, 962, g_cyBorg ? CY_RED : CY_TEALD);
        snprintf(t, sizeof t, "FULL BORG  %d/%d", filled, total);
        Set_Text(g_setFontSmall, g_cyBorg ? CY_RED : CY_TXT, 52, 938, CY_LX1, 974, t, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Text(g_setFontSmall, CY_DIM, 52, 974, CY_LX1, 1006, g_cyBorg ? "30% less damage taken" : endOk ? "fill every slot: -30% damage" : "fill every slot (END 10)", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Fill(30, 1030, 42, 1042, g_cyCO ? CY_RED : endOk && (g_cyBorg || over) ? RGB(200, 120, 40) : CY_TEALD);
        Set_Text(g_setFontSmall, g_cyCO ? CY_RED : CY_TXT, 52, 1018, CY_LX1, 1054, "CHROME OVERLOAD", DT_LEFT | DT_SINGLELINE | DT_VCENTER);
        Set_Text(g_setFontSmall, CY_DIM, 52, 1054, CY_LX1, 1170, g_cyCO ? "ACTIVE: +50% damage, +50 DR, +50% speed, kills heal 20% and add 3 s" : !endOk ? "needs Endurance 10" : over ? coTxt : g_cyBorg ? "2% chance per hit you land" : "over capacity or full borg: 2% per hit; over capacity: kills too", DT_LEFT | DT_WORDBREAK);
    }
    Set_Fill(24, SET_H - 86, SET_W - 24, SET_H - 83, CY_TEALD);
    Set_Text(g_setFontSmall, CY_DIM, 30, SET_H - 76, SET_W - 30, SET_H - 20, g_cyFromDoc ? "Point + trigger   |   stick: move   |   B: back to talking" : "Point + trigger   |   stick: move   |   B: back", DT_CENTER | DT_SINGLELINE | DT_VCENTER);
}
static void Cy_Say(const char *m) { snprintf(g_cyMsg, sizeof g_cyMsg, "%s", m); g_cyMsgUntil = QpcMs() + 5000.0; g_setDirty = true; }
static void Cy_Press(int btn)
{
    const CyImpl *it[CY_LISTMAX]; int ni = Cy_SlotItems(g_cySlot, it, CY_LISTMAX);
    if (!ni) return;
    const CyImpl *c = it[g_cyItem < ni ? g_cyItem : 0];
    Cy_Say(btn == 0 ? Cy_Install(c) : Cy_Remove(c));
    Cy_Refresh();
}
/* where the aiming hand points on the panel (pixels); false off the panel. Also places the cursor. */
static bool Cy_Pointer(float *px, float *py)
{
    TrackedDevicePose_t ps[FNVR_MAXDEV]; int h = g_leftHanded ? 0 : 1; bool hit = false;
    g_vrSystem->GetDeviceToAbsoluteTrackingPose(ETrackingUniverseOrigin_TrackingUniverseStanding, 0.0f, ps, FNVR_MAXDEV);
    if (g_handIdx[h] < FNVR_MAXDEV && ps[g_handIdx[h]].bPoseIsValid) {
        const float (*m)[4] = ps[g_handIdx[h]].mDeviceToAbsoluteTracking.m;
        float o = g_aimPitchOffsetDeg / RAD2DEG, org[3], dir[3], C[3], X[3], Y[3], Z[3];
        for (int k = 0; k < 3; k++) { org[k] = m[k][3]; dir[k] = -m[k][2] * cosf(o) + m[k][1] * sinf(o); }
        for (int k = 0; k < 3; k++) { C[k] = g_setPose.m[k][3]; X[k] = g_setPose.m[k][0]; Y[k] = g_setPose.m[k][1]; Z[k] = g_setPose.m[k][2]; }
        float dn = V3Dot(dir, Z);
        if (dn < -0.05f) {
            float d[3]; V3Sub(d, C, org); float t = V3Dot(d, Z) / dn;
            if (t > 0.02f && t < 4.0f) {
                float P[3]; for (int k = 0; k < 3; k++) P[k] = org[k] + dir[k] * t;
                float q[3]; V3Sub(q, P, C);
                float W = g_setWidthM, H = g_setWidthM * SET_H / SET_W, u = V3Dot(q, X) / W + 0.5f, v = 0.5f - V3Dot(q, Y) / H;
                if (u >= 0 && u <= 1 && v >= 0 && v <= 1) {
                    hit = true; *px = u * SET_W; *py = v * SET_H;
                    HmdMatrix34_t cm = g_setPose; for (int k = 0; k < 3; k++) cm.m[k][3] = P[k] + Z[k] * 0.004f;
                    if (g_setCurOv) { g_vrOverlay->SetOverlayTransformAbsolute(g_setCurOv, ETrackingUniverseOrigin_TrackingUniverseStanding, &cm); if (!g_setCurShown) { g_vrOverlay->ShowOverlay(g_setCurOv); g_setCurShown = true; } }
                }
            }
        }
    }
    if (!hit && g_setCurShown && g_setCurOv) { g_vrOverlay->HideOverlay(g_setCurOv); g_setCurShown = false; }
    return hit;
}
static void Cy_Update(const VRControllerState_t *mv, const VRControllerState_t *am, bool okMv, bool okAm, bool trigEdge, bool aEdge, bool bEdge)
{
    static double navAt = 0; static int navDir = 0, sideDir = 0;
    const CyImpl *it[CY_LISTMAX]; int ni = Cy_SlotItems(g_cySlot, it, CY_LISTMAX);
    float px = 0, py = 0; int hk = 0, hi = -1;
    if (Cy_Pointer(&px, &py)) {
        if (px >= CY_LX0 && px <= CY_LX1 && py >= CY_Y0 && py < CY_Y0 + CY_NSLOT * CY_SLH) { hk = 1; hi = (int)((py - CY_Y0) / CY_SLH); }
        else if (px >= CY_RX0 && px <= CY_RX1 && py >= CY_Y0 && py < CY_Y0 + (ni - g_cyTop < CY_ROWS ? ni - g_cyTop : CY_ROWS) * CY_ITH) { hk = 2; hi = g_cyTop + (int)((py - CY_Y0) / CY_ITH); }
        else if (ni > CY_ROWS && px >= CY_RX0 && px <= CY_RX1 && py >= CY_MOREY0 && py < CY_MOREY1) { hk = 4; hi = px < (CY_RX0 + CY_RX1) / 2 ? 0 : 1; }
        else if (g_cyLook) {   /* (the picker) */
            float dx = px - LK_CX, dy = py - LK_CY;
            if (dx * dx + dy * dy <= (LK_R + 14.0f) * (LK_R + 14.0f)) { hk = 6; hi = 0; }
            else if (px >= LK_X0 - 10 && px <= LK_X1 + 10 && py >= LK_SY0 - 14 && py <= LK_SY1 + 14) { hk = 7; hi = 0; }
            else if (px >= LK_X0 && px <= LK_X1 && py >= LK_FY0 && py <= LK_FY1) { hk = 8; hi = px < (LK_X0 + LK_X1) / 2 ? 0 : 1; }
            else if (py >= CY_BTNY0 && py <= CY_BTNY1 && px >= CY_RX0 && px <= CY_RX1) { hk = 3; hi = 0; }
        }
        else if (ni && Cy_IsBladeId(it[g_cyItem < ni ? g_cyItem : 0]->id) && py >= CY_BLY0 && py <= CY_BLY1 && px >= CY_RX0 && px <= CY_RX1) { hk = 5; hi = px < (CY_RX0 + CY_RX1) / 2 ? 0 : 1; }
        else if (py >= CY_BTNY0 && py <= CY_BTNY1 && px >= CY_RX0 && px <= CY_RX1) { hk = 3; hi = px < (CY_RX0 + CY_RX1) / 2 ? 0 : 1; }
    }
    if (g_cyLook && !(ni && Cy_IsBladeId(it[g_cyItem < ni ? g_cyItem : 0]->id))) g_cyLook = false;
    {   /* dragging on the wheel or the slider while the trigger is held */
        static bool drag = false; bool held = okAm && am->rAxis[1].x > 0.55f;
        if (g_cyLook && held && (hk == 6 || hk == 7)) {
            if (hk == 6) { float dx = px - LK_CX, dy = LK_CY - py, d = sqrtf(dx * dx + dy * dy) / LK_R;
                g_mbSat = d > 1.0f ? 1.0f : d; g_mbHue = atan2f(dy, dx) * 57.29578f; if (g_mbHue < 0) g_mbHue += 360.0f; }
            else { float v = (px - LK_X0) / (float)(LK_X1 - LK_X0); g_mbVal = v < 0 ? 0 : v > 1 ? 1 : v; }
            static double bz = 0; if (QpcMs() > bz) { bz = QpcMs() + 80.0; Set_Buzz(120); }
            g_setDirty = true; drag = true;
        } else if (drag && !held) { drag = false; MB_SaveIni(); Log("Mantis blades: colour set - hue %.0f, saturation %.2f, light %.2f", g_mbHue, g_mbSat, g_mbVal); }
    }
    if (hk != g_cyHoverKind || hi != g_cyHoverIdx) { g_cyHoverKind = hk; g_cyHoverIdx = hi; g_setDirty = true; if (hk) Set_Buzz(250); }
    if (trigEdge && hk) {
        if (hk == 1) { g_cySlot = hi; g_cyItem = 0; g_cyTop = 0; g_cyCol = 0; Set_Buzz(700); }
        else if (hk == 2) { g_cyItem = hi; g_cyCol = 1; Set_Buzz(700); }
        else if (hk == 3 && g_cyLook) { g_cyLook = false; Set_Buzz(600); }
        else if (hk == 6 || hk == 7) { }   /* (handled by the drag above) */
        else if (hk == 8) { g_mbMatte = hi == 1; MB_SaveIni(); Set_Buzz(600); Log("Mantis blades: finish set to %s", g_mbMatte ? "matte" : "shiny"); }
        else if (hk == 3) { g_cyCol = 2; g_cyBtn = hi; Cy_Press(hi); }
        else if (hk == 5) {   /* blade colour (next one) / finish (shiny <-> matte), kept in FNVR.ini */
            if (hi == 0) g_cyLook = true; else { g_mbMatte = !g_mbMatte; MB_SaveIni(); Log("Mantis blades: finish set to %s", g_mbMatte ? "matte" : "shiny"); }
            Set_Buzz(600);
        }
        else if (hk == 4) {   /* a page back or on */
            int to = hi ? g_cyTop + CY_ROWS : g_cyTop - CY_ROWS; if (to > ni - CY_ROWS) to = ni - CY_ROWS; if (to < 0) to = 0;
            g_cyTop = to; g_cyItem = to; g_cyCol = 1; Set_Buzz(500);
        }
        g_setDirty = true;
    } else if (aEdge || (trigEdge && !hk)) {
        if (g_cyCol == 0) { g_cyCol = 1; g_cyItem = 0; }
        else if (g_cyCol == 1) { g_cyCol = 2; g_cyBtn = Cy_InstIdx(ni ? it[g_cyItem]->id : "") >= 0 ? 1 : 0; }
        else Cy_Press(g_cyBtn);
        g_setDirty = true; Set_Buzz(700);
    }
    float sy = 0, sx = 0;
    if (okMv) { sy = mv->rAxis[0].y; sx = mv->rAxis[0].x; }
    if (okAm && fabsf(am->rAxis[0].y) > fabsf(sy)) sy = am->rAxis[0].y;
    if (okAm && fabsf(am->rAxis[0].x) > fabsf(sx)) sx = am->rAxis[0].x;
    int nd = fabsf(sy) > 0.6f && fabsf(sy) > fabsf(sx) ? (sy > 0 ? -1 : 1) : 0;
    int sd = fabsf(sx) > 0.6f && fabsf(sx) >= fabsf(sy) ? (sx > 0 ? 1 : -1) : 0;
    double now = QpcMs();
    bool step = false;
    if (nd != navDir) { navDir = nd; navAt = now; step = nd != 0; }
    else if (nd && now - navAt > 380.0) { navAt = now - 290.0; step = true; }
    if (step) {
        if (g_cyCol == 0) { g_cySlot = (g_cySlot + nd + CY_NSLOT) % CY_NSLOT; g_cyItem = 0; g_cyTop = 0; }
        else if (g_cyCol == 1 && ni) g_cyItem = (g_cyItem + nd + ni) % ni;
        g_setDirty = true; Set_Buzz(300);
    }
    if (sd != sideDir) {
        sideDir = sd;
        if (sd) {
            if (g_cyCol == 2) { if (sd > 0 && g_cyBtn == 0) g_cyBtn = 1; else if (sd < 0 && g_cyBtn == 1) g_cyBtn = 0; else if (sd < 0) g_cyCol = 1; }
            else g_cyCol = sd > 0 ? (g_cyCol + 1 > 2 ? 2 : g_cyCol + 1) : (g_cyCol > 0 ? g_cyCol - 1 : 0);
            g_setDirty = true; Set_Buzz(300);
        }
    }
    if (bEdge && g_cyLook) { g_cyLook = false; g_setDirty = true; Set_Buzz(600); bEdge = false; }
    if (bEdge) {
        if (g_cyFromDoc) Settings_Close();
        else { g_setPage = SP_MAIN; g_setSel = g_setPageSel[SP_MAIN]; g_setScroll = 0; g_setDirty = true; Set_Buzz(900); }
    }
    {   /* (the caps and capacity shown stay current) */
        static double redraw = 0; if (now > redraw) { redraw = now + 1000.0; Cy_Refresh(); g_setDirty = true; }
    }
}

/* (FNVR settings > Cyberware: the page opened from the settings list - B goes back to it) */
static void Cy_EnterFromSettings(void) { g_cyFromDoc = false; g_cyCol = 0; g_cyMsgUntil = 0; Cy_Refresh(); }

