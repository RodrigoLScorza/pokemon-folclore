@ Pokémon: Folclore — ginásio 5 (Fantasma), líder Dona Lurdes, na Vila Candeia.

FolcloreBrasaAlta_Gym_MapScripts::
	.byte 0

FolcloreBrasaAlta_Gym_EventScript_Malasartes::
	trainerbattle_single TRAINER_NORMAN_1, FolcloreBrasaAlta_Gym_Text_MalasartesIntro, FolcloreBrasaAlta_Gym_Text_MalasartesDerrota, FolcloreBrasaAlta_Gym_EventScript_MalasartesVencida, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_FACADE, FolcloreBrasaAlta_Gym_EventScript_DarTM
	msgbox FolcloreBrasaAlta_Gym_Text_MalasartesDepois, MSGBOX_DEFAULT
	release
	end

FolcloreBrasaAlta_Gym_EventScript_MalasartesVencida::
	message FolcloreBrasaAlta_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreBrasaAlta_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_PETALBURG_GYM
	setflag FLAG_BADGE06_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 6
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_FLAMETHROWER
	setflag FLAG_RECEIVED_TM_FACADE
	msgbox FolcloreBrasaAlta_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreBrasaAlta_Gym_EventScript_DarTM::
	giveitem ITEM_TM_FLAMETHROWER
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_FACADE
	msgbox FolcloreBrasaAlta_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreBrasaAlta_Gym_EventScript_Foguista::
	trainerbattle_single TRAINER_HAYDEN, FolcloreBrasaAlta_Gym_Text_FoguistaIntro, FolcloreBrasaAlta_Gym_Text_FoguistaDerrota
	msgbox FolcloreBrasaAlta_Gym_Text_FoguistaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreBrasaAlta_Gym_EventScript_Ferreiro::
	trainerbattle_single TRAINER_LAURA, FolcloreBrasaAlta_Gym_Text_FerreiroIntro, FolcloreBrasaAlta_Gym_Text_FerreiroDerrota
	msgbox FolcloreBrasaAlta_Gym_Text_FerreiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreBrasaAlta_Gym_EventScript_Malabarista::
	trainerbattle_single TRAINER_WALTER_1, FolcloreBrasaAlta_Gym_Text_MalabaristaIntro, FolcloreBrasaAlta_Gym_Text_MalabaristaDerrota
	msgbox FolcloreBrasaAlta_Gym_Text_MalabaristaDepois, MSGBOX_AUTOCLOSE
	end

FolcloreBrasaAlta_Gym_EventScript_Guia::
	msgbox FolcloreBrasaAlta_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreBrasaAlta_Gym_Text_Guia:
	.string "E aí, {PLAYER}! O MALASARTES usa\n"
	.string "Pokémon de fogo.\p"
	.string "ÁGUA, PEDRA e TERRA apagam essa\n"
	.string "fogueira. E não acredite em\l"
	.string "nada que ele disser!$"

FolcloreBrasaAlta_Gym_Text_MalasartesIntro:
	.string "Muito prazer, sou o MALASARTES!\p"
	.string "Já vendi sopa de pedra pra\n"
	.string "fazendeiro e urubu falante pra\l"
	.string "rico ganancioso.\p"
	.string "Hoje vou te vender uma derrota.\n"
	.string "E é de graça!$"

FolcloreBrasaAlta_Gym_Text_MalasartesDerrota:
	.string "Ora, ora! Quem foi enganado fui\n"
	.string "eu!$"

FolcloreBrasaAlta_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "FOGUEIRA do MALASARTES.$"

FolcloreBrasaAlta_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA FOGUEIRA, os\n"
	.string "Pokémon até o nível 70 te\l"
	.string "obedecem.\p"
	.string "E toma isto. Esse é sem truque,\n"
	.string "palavra de honra!$"

FolcloreBrasaAlta_Gym_Text_ExplicaTM:
	.string "É o LANÇA-CHAMAS. Forte e\n"
	.string "certeiro.\p"
	.string "Ah, e o vulcão... vi gente de roupa\n"
	.string "escura subindo o MONTE BRASA de\l"
	.string "madrugada. Coisa boa não é.$"

FolcloreBrasaAlta_Gym_Text_MalasartesDepois:
	.string "Volte sempre! Na próxima eu te\n"
	.string "vendo uma panela que cozinha\l"
	.string "sozinha.$"

FolcloreBrasaAlta_Gym_Text_FoguistaIntro:
	.string "Eu alimento a fornalha do\n"
	.string "ginásio. Tá quente aqui, hein?$"

FolcloreBrasaAlta_Gym_Text_FoguistaDerrota:
	.string "Apagou a fornalha!$"

FolcloreBrasaAlta_Gym_Text_FoguistaDepois:
	.string "As colunas só têm uma passagem\n"
	.string "por fileira.$"

FolcloreBrasaAlta_Gym_Text_FerreiroIntro:
	.string "Malho o ferro enquanto está\n"
	.string "quente!$"

FolcloreBrasaAlta_Gym_Text_FerreiroDerrota:
	.string "Esfriou...$"

FolcloreBrasaAlta_Gym_Text_FerreiroDepois:
	.string "O MALASARTES vive contando\n"
	.string "história. Metade é mentira.$"

FolcloreBrasaAlta_Gym_Text_MalabaristaIntro:
	.string "Malabares de fogo! Respeitável\n"
	.string "público!$"

FolcloreBrasaAlta_Gym_Text_MalabaristaDerrota:
	.string "Queimei a mão!$"

FolcloreBrasaAlta_Gym_Text_MalabaristaDepois:
	.string "O show tem que continuar... lá\n"
	.string "com o chefe.$"
