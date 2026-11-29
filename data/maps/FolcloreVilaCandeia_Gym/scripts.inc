@ Pokémon: Folclore — ginásio 5 (Fantasma), líder Dona Lurdes, na Vila Candeia.

FolcloreVilaCandeia_Gym_MapScripts::
	.byte 0

FolcloreVilaCandeia_Gym_EventScript_Lurdes::
	trainerbattle_single TRAINER_WINONA_1, FolcloreVilaCandeia_Gym_Text_LurdesIntro, FolcloreVilaCandeia_Gym_Text_LurdesDerrota, FolcloreVilaCandeia_Gym_EventScript_LurdesVencida, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_AERIAL_ACE, FolcloreVilaCandeia_Gym_EventScript_DarTM
	msgbox FolcloreVilaCandeia_Gym_Text_LurdesDepois, MSGBOX_DEFAULT
	release
	end

FolcloreVilaCandeia_Gym_EventScript_LurdesVencida::
	message FolcloreVilaCandeia_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreVilaCandeia_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_FORTREE_GYM
	setflag FLAG_BADGE05_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 5
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_SHADOW_BALL
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	msgbox FolcloreVilaCandeia_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreVilaCandeia_Gym_EventScript_DarTM::
	giveitem ITEM_TM_SHADOW_BALL
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_AERIAL_ACE
	msgbox FolcloreVilaCandeia_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreVilaCandeia_Gym_EventScript_Rezadeira::
	trainerbattle_single TRAINER_CHANDLER, FolcloreVilaCandeia_Gym_Text_RezIntro, FolcloreVilaCandeia_Gym_Text_RezDerrota
	msgbox FolcloreVilaCandeia_Gym_Text_RezDepois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaCandeia_Gym_EventScript_Benzedeira::
	trainerbattle_single TRAINER_CRISTIN_1, FolcloreVilaCandeia_Gym_Text_BenzIntro, FolcloreVilaCandeia_Gym_Text_BenzDerrota
	msgbox FolcloreVilaCandeia_Gym_Text_BenzDepois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaCandeia_Gym_EventScript_Vidente::
	trainerbattle_single TRAINER_MARK, FolcloreVilaCandeia_Gym_Text_VidIntro, FolcloreVilaCandeia_Gym_Text_VidDerrota
	msgbox FolcloreVilaCandeia_Gym_Text_VidDepois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaCandeia_Gym_EventScript_Guia::
	msgbox FolcloreVilaCandeia_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreVilaCandeia_Gym_Text_Guia:
	.string "E aí, {PLAYER}! A DONA LURDES usa\n"
	.string "Pokémon fantasma.\p"
	.string "Golpes NORMAIS e de LUTA nem\n"
	.string "encostam neles. Use FANTASMA ou\l"
	.string "SOMBRIO!$"

FolcloreVilaCandeia_Gym_Text_LurdesIntro:
	.string "Chega mais, meu filho. Sou a\n"
	.string "DONA LURDES.\p"
	.string "Faz sessenta anos que eu benzo\n"
	.string "quem passa por esta vila.\p"
	.string "Meus Pokémon andam com as almas\n"
	.string "da noite. Vamos ver se você tem\l"
	.string "coragem!$"

FolcloreVilaCandeia_Gym_Text_LurdesDerrota:
	.string "Ê, menino abençoado!$"

FolcloreVilaCandeia_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "CANDEIA da DONA LURDES.$"

FolcloreVilaCandeia_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA CANDEIA, os\n"
	.string "Pokémon até o nível 60 te\l"
	.string "obedecem.\p"
	.string "Leva isto também, pra proteger.$"

FolcloreVilaCandeia_Gym_Text_ExplicaTM:
	.string "É a BOLA SOMBRIA. Ela pode\n"
	.string "baixar a defesa especial do\l"
	.string "alvo.\p"
	.string "E escuta: sinto uma sombra\n"
	.string "pesada sobre a SCORZA. Cuidado\l"
	.string "com quem você confia por lá.$"

FolcloreVilaCandeia_Gym_Text_LurdesDepois:
	.string "Deus te acompanhe, meu filho.$"

FolcloreVilaCandeia_Gym_Text_RezIntro:
	.string "Pai-nosso, ave-maria... e uma\n"
	.string "batalha!$"

FolcloreVilaCandeia_Gym_Text_RezDerrota:
	.string "Faltou reza!$"

FolcloreVilaCandeia_Gym_Text_RezDepois:
	.string "A DONA LURDES nunca perdeu de\n"
	.string "quem tem medo do escuro.$"

FolcloreVilaCandeia_Gym_Text_BenzIntro:
	.string "Arruda, alecrim e Pokémon\n"
	.string "fantasma!$"

FolcloreVilaCandeia_Gym_Text_BenzDerrota:
	.string "Meu galho de arruda secou!$"

FolcloreVilaCandeia_Gym_Text_BenzDepois:
	.string "Os corredores são escuros, mas\n"
	.string "o caminho é reto.$"

FolcloreVilaCandeia_Gym_Text_VidIntro:
	.string "Eu já vi o seu futuro... você\n"
	.string "perde!$"

FolcloreVilaCandeia_Gym_Text_VidDerrota:
	.string "Errei a previsão.$"

FolcloreVilaCandeia_Gym_Text_VidDepois:
	.string "Vejo fogo no seu caminho. Muito\n"
	.string "fogo.$"
