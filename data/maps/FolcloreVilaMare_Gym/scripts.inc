@ Pokémon: Folclore — ginásio 2 (Água), líder Janaína, na Vila Maré.

FolcloreVilaMare_Gym_MapScripts::
	.byte 0

FolcloreVilaMare_Gym_EventScript_Janaina::
	trainerbattle_single TRAINER_ROXANNE_1, FolcloreVilaMare_Gym_Text_JanainaIntro, FolcloreVilaMare_Gym_Text_JanainaDerrota, FolcloreVilaMare_Gym_EventScript_JanainaVencida, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, FolcloreVilaMare_Gym_EventScript_DarTM
	msgbox FolcloreVilaMare_Gym_Text_JanainaDepois, MSGBOX_DEFAULT
	release
	end

FolcloreVilaMare_Gym_EventScript_JanainaVencida::
	message FolcloreVilaMare_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreVilaMare_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_RUSTBORO_GYM
	setflag FLAG_BADGE01_GET
	setvar VAR_0x8008, 1
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_WATER_PULSE
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox FolcloreVilaMare_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreVilaMare_Gym_EventScript_DarTM::
	giveitem ITEM_TM_WATER_PULSE
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ROCK_TOMB
	msgbox FolcloreVilaMare_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreVilaMare_Gym_EventScript_Boia1::
	trainerbattle_single TRAINER_JOSH, FolcloreVilaMare_Gym_Text_Boia1Intro, FolcloreVilaMare_Gym_Text_Boia1Derrota
	msgbox FolcloreVilaMare_Gym_Text_Boia1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaMare_Gym_EventScript_Marujo::
	trainerbattle_single TRAINER_TOMMY, FolcloreVilaMare_Gym_Text_MarujoIntro, FolcloreVilaMare_Gym_Text_MarujoDerrota
	msgbox FolcloreVilaMare_Gym_Text_MarujoDepois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaMare_Gym_EventScript_Boia2::
	trainerbattle_single TRAINER_MARC, FolcloreVilaMare_Gym_Text_Boia2Intro, FolcloreVilaMare_Gym_Text_Boia2Derrota
	msgbox FolcloreVilaMare_Gym_Text_Boia2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreVilaMare_Gym_EventScript_Guia::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RUSTBORO_GYM, FolcloreVilaMare_Gym_EventScript_GuiaDepois
	msgbox FolcloreVilaMare_Gym_Text_Guia, MSGBOX_DEFAULT
	release
	end

FolcloreVilaMare_Gym_EventScript_GuiaDepois::
	msgbox FolcloreVilaMare_Gym_Text_GuiaDepois, MSGBOX_DEFAULT
	release
	end

FolcloreVilaMare_Gym_EventScript_Estatua::
	goto_if_set FLAG_BADGE01_GET, FolcloreVilaMare_Gym_EventScript_EstatuaVencida
	msgbox FolcloreVilaMare_Gym_Text_Estatua, MSGBOX_SIGN
	end

FolcloreVilaMare_Gym_EventScript_EstatuaVencida::
	msgbox FolcloreVilaMare_Gym_Text_EstatuaVencida, MSGBOX_SIGN
	end

FolcloreVilaMare_Gym_Text_Guia:
	.string "E aí, {PLAYER}! A JANAÍNA usa\n"
	.string "Pokémon de ÁGUA.\p"
	.string "Pokémon de PLANTA e ELÉTRICO\n"
	.string "levam vantagem aqui!$"

FolcloreVilaMare_Gym_Text_GuiaDepois:
	.string "Venceu a JANAÍNA! Que onda!$"

FolcloreVilaMare_Gym_Text_JanainaIntro:
	.string "Sou a JANAÍNA, líder da VILA MARÉ.\p"
	.string "Cresci no mar, ouvindo o canto da\n"
	.string "IARA. A maré nunca para...\p"
	.string "Vamos ver se você aguenta a onda!$"

FolcloreVilaMare_Gym_Text_JanainaDerrota:
	.string "Você nadou contra a maré e\n"
	.string "chegou do outro lado!$"

FolcloreVilaMare_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA MARÉ\n"
	.string "da JANAÍNA.$"

FolcloreVilaMare_Gym_Text_InsigniaInfo:
	.string "A INSÍGNIA MARÉ mostra que você\n"
	.string "respeita o mar.\p"
	.string "Leve também este presente.$"

FolcloreVilaMare_Gym_Text_ExplicaTM:
	.string "É o PULSO D'ÁGUA. Às vezes deixa\n"
	.string "o inimigo confuso.$"

FolcloreVilaMare_Gym_Text_JanainaDepois:
	.string "O mangue ao sul está secando...\p"
	.string "Se você vir a IARA por lá, proteja\n"
	.string "ela, por favor.$"

FolcloreVilaMare_Gym_Text_Boia1Intro:
	.string "Com a minha boia eu não afundo!$"

FolcloreVilaMare_Gym_Text_Boia1Derrota:
	.string "Afundei...$"

FolcloreVilaMare_Gym_Text_Boia1Depois:
	.string "A JANAÍNA me ensinou a nadar!$"

FolcloreVilaMare_Gym_Text_MarujoIntro:
	.string "Marujo que se preza enfrenta\n"
	.string "qualquer tempestade!$"

FolcloreVilaMare_Gym_Text_MarujoDerrota:
	.string "Fui a pique!$"

FolcloreVilaMare_Gym_Text_MarujoDepois:
	.string "Respeite o mar, e o mar respeita\n"
	.string "você.$"

FolcloreVilaMare_Gym_Text_Boia2Intro:
	.string "Ei! Aqui é a parte rasa!$"

FolcloreVilaMare_Gym_Text_Boia2Derrota:
	.string "Engoli água...$"

FolcloreVilaMare_Gym_Text_Boia2Depois:
	.string "Um dia vou nadar até o píer!$"

FolcloreVilaMare_Gym_Text_Estatua:
	.string "GINÁSIO POKéMON DA VILA MARÉ\n"
	.string "Treinadores certificados:\l"
	.string "JANAÍNA$"

FolcloreVilaMare_Gym_Text_EstatuaVencida:
	.string "GINÁSIO POKéMON DA VILA MARÉ\n"
	.string "Treinadores certificados:\l"
	.string "JANAÍNA, {PLAYER}$"
