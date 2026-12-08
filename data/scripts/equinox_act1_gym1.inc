@ ============================================================================
@ POKEMON EQUINOX — ACT I STORY SCRIPTS (NEW GAME THROUGH GYM 1: KEEPER PETRA)
@ ============================================================================

Equinox_Script_FirstlightIntro::
    lockall
    msgbox Equinox_Text_FrozenEquinoxIntro, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_INTRO_DONE
    setvar VAR_EQUINOX_LEVEL_CAP, EQUINOX_CAP_GYM_1
    setvar VAR_EQUINOX_SHARDS_COUNT, 0
    releaseall
    end

Equinox_Script_Route101StarterRescue::
    lockall
    msgbox Equinox_Text_BirchCornered, MSGBOX_DEFAULT
    msgbox Equinox_Text_ChooseStarterPrompt, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, YES, Equinox_Script_GiveMudkip
    msgbox Equinox_Text_ChooseCyndaquil, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, YES, Equinox_Script_GiveCyndaquil
    goto Equinox_Script_GiveBulbasaur

Equinox_Script_GiveBulbasaur::
    givemon SPECIES_BULBASAUR, 5, ITEM_NONE
    setvar VAR_EQUINOX_STARTER_CHOICE, SPECIES_BULBASAUR
    goto Equinox_Script_FinishStarter

Equinox_Script_GiveCyndaquil::
    givemon SPECIES_CYNDAQUIL, 5, ITEM_NONE
    setvar VAR_EQUINOX_STARTER_CHOICE, SPECIES_CYNDAQUIL
    goto Equinox_Script_FinishStarter

Equinox_Script_GiveMudkip::
    givemon SPECIES_MUDKIP, 5, ITEM_NONE
    setvar VAR_EQUINOX_STARTER_CHOICE, SPECIES_MUDKIP
    goto Equinox_Script_FinishStarter

Equinox_Script_FinishStarter::
    setflag FLAG_EQUINOX_GOT_STARTER
    setflag FLAG_EQUINOX_SHOW_FOLLOWER
    setvar VAR_EQUINOX_STORY_SCENE, 1
    msgbox Equinox_Text_GotStarterAndPokedex, MSGBOX_DEFAULT
    releaseall
    end

Equinox_Script_Route103RivalBattle::
    lockall
    msgbox Equinox_Text_Rival103Intro, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_RIVAL_103_DONE
    setvar VAR_EQUINOX_STORY_SCENE, 2
    msgbox Equinox_Text_Rival103Outro, MSGBOX_DEFAULT
    releaseall
    end

Equinox_Script_DaylightRift1::
    lockall
    msgbox Equinox_Text_Rift1Enter, MSGBOX_DEFAULT
    setvar VAR_EQUINOX_RIFT_LIGHT_METER, 100
    msgbox Equinox_Text_Rift1GuardianDefeated, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_RIFT_1_CLEARED
    setflag FLAG_EQUINOX_SHARD_1_OBTAINED
    addvar VAR_EQUINOX_SHARDS_COUNT, 1
    setvar VAR_EQUINOX_STORY_SCENE, 3
    msgbox Equinox_Text_GotShard1, MSGBOX_DEFAULT
    releaseall
    end

Equinox_Script_TwilightThicketGrunt::
    lockall
    msgbox Equinox_Text_ThicketGruntIntro, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_THICKET_GRUNT_DONE
    msgbox Equinox_Text_GotExpShare, MSGBOX_DEFAULT
    releaseall
    end

Equinox_Script_MarrowPlazaVesper::
    lockall
    msgbox Equinox_Text_VesperDebut, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_VESPER_PLAZA_DONE
    setvar VAR_EQUINOX_STORY_SCENE, 4
    releaseall
    end

Equinox_Script_Gym1KeeperPetra::
    lockall
    msgbox Equinox_Text_PetraIntro, MSGBOX_DEFAULT
    setflag FLAG_EQUINOX_GYM1_PETRA_BEATEN
    setflag FLAG_BADGE01_GET
    setvar VAR_EQUINOX_STORY_SCENE, 5
    msgbox Equinox_Text_PetraStoneBadgeCut, MSGBOX_DEFAULT
    releaseall
    end

Equinox_Text_FrozenEquinoxIntro:
    .string "Six months ago, Solaria's sun froze\n"
    .string "half-sunk at 6:00 PM.\p"
    .string "Clocks stand still under twilight\n"
    .string "while Daylight Rifts tear the sky.$"

Equinox_Text_BirchCornered:
    .string "PROF. BIRCH: Watch out! A Rift-\n"
    .string "agitated POOCHYENA is lunging!\p"
    .string "Grab a partner from my bag and help\n"
    .string "me drive it back!$"

Equinox_Text_ChooseStarterPrompt:
    .string "Pick MUDKIP (Water) right now?\n"
    .string "(Select NO to check CYNDAQUIL or BULBASAUR)$"

Equinox_Text_ChooseCyndaquil:
    .string "Pick CYNDAQUIL (Fire) instead?\n"
    .string "(Select NO to pick BULBASAUR)$"

Equinox_Text_GotStarterAndPokedex:
    .string "You received your partner POKEMON,\n"
    .string "the POKEDEX, and a POKEVIAL!\p"
    .string "Your party lead will trail beside you\n"
    .string "through Solaria's twilight routes.$"

Equinox_Text_Rival103Intro:
    .string "RIVAL: The wind over Route 103 is\n"
    .string "unusually strong today. Let's test\l"
    .string "our team at the frozen-sun overlook!$"

Equinox_Text_Rival103Outro:
    .string "RIVAL: Strong bond! Head back to\n"
    .string "BIRCH for RUNNING SHOES and your\l"
    .string "MISSION LOG.$"

Equinox_Text_Rift1Enter:
    .string "Two PENUMBRA GRUNTS bolted from a\n"
    .string "shimmering bush beside a solar tear!\p"
    .string "Stepping into DAYLIGHT RIFT #1...\n"
    .string "Watch your Light Meter!$"

Equinox_Text_Rift1GuardianDefeated:
    .string "The Rift Guardian BUTTERFREE fades\n"
    .string "back into golden-violet light!$"

Equinox_Text_GotShard1:
    .string "You claimed GNOMON SHARD #1!\n"
    .string "SHARDS: 1/5  |  CAP: Lv.17$"

Equinox_Text_ThicketGruntIntro:
    .string "PENUMBRA GRUNT: Hands off the\n"
    .string "DEVON researcher's field notes!$"

Equinox_Text_GotExpShare:
    .string "The researcher thanks you and hands\n"
    .string "over the EXP. SHARE before MARROW QUAY.$"

Equinox_Text_VesperDebut:
    .string "VESPER: A traveler who walks inside\n"
    .string "a Rift unharmed... Intriguing.\p"
    .string "The Gnomon's truth is not yours to\n"
    .string "claim.$"

Equinox_Text_PetraIntro:
    .string "KEEPER PETRA: Quarry stone holds\n"
    .string "memory. Show me your resolve before\l"
    .string "the STONE BADGE!$"

Equinox_Text_PetraStoneBadgeCut:
    .string "You earned the STONE BADGE and\n"
    .string "HM01 CUT! Level cap stays Lv. 17\n"
    .string "until DEWLIGHT ISLE (Gym 2).$"
