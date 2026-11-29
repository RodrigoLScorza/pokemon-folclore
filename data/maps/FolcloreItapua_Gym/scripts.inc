FolcloreItapua_Gym_MapScripts::
	.byte 0

FolcloreItapua_Gym_EventScript_Lider::
	trainerbattle_single TRAINER_TATE_AND_LIZA_1, FolcloreItapua_Gym_Text_LiderIntro, FolcloreItapua_Gym_Text_LiderDerrota, FolcloreItapua_Gym_EventScript_LiderVencido, NO_MUSIC
	goto_if_unset FLAG_RECEIVED_TM_CALM_MIND, FolcloreItapua_Gym_EventScript_DarTM
	msgbox FolcloreItapua_Gym_Text_LiderDepois, MSGBOX_DEFAULT
	release
	end

FolcloreItapua_Gym_EventScript_LiderVencido::
	message FolcloreItapua_Gym_Text_RecebeuInsignia
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox FolcloreItapua_Gym_Text_InsigniaInfo, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_MOSSDEEP_GYM
	setflag FLAG_BADGE07_GET
	addvar VAR_FOLCLORE_PROGRESS, 1
	setvar VAR_0x8008, 7
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_ROCK_TOMB
	setflag FLAG_RECEIVED_TM_CALM_MIND
	msgbox FolcloreItapua_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreItapua_Gym_EventScript_DarTM::
	giveitem ITEM_TM_ROCK_TOMB
	goto_if_eq VAR_RESULT, 0, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_CALM_MIND
	msgbox FolcloreItapua_Gym_Text_ExplicaTM, MSGBOX_DEFAULT
	release
	end

FolcloreItapua_Gym_Text_LiderIntro:
	.string "Sou o BENTO. Quarenta anos\n"
	.string "quebrando pedra nesta praia.\p"
	.string "Meus Pokémon são duros como\n"
	.string "rocha. Se você quiser passar,\l"
	.string "vai ter que rachar a gente!$"

FolcloreItapua_Gym_Text_LiderDerrota:
	.string "Rachou mesmo! Que força!$"

FolcloreItapua_Gym_Text_RecebeuInsignia:
	.string "{PLAYER} recebeu a INSÍGNIA\n"
	.string "ROCHEDO do BENTO.$"

FolcloreItapua_Gym_Text_InsigniaInfo:
	.string "Com a INSÍGNIA ROCHEDO, os\n"
	.string "Pokémon até o nível 80 te\l"
	.string "obedecem.\p"
	.string "E leva isto também.$"

FolcloreItapua_Gym_Text_ExplicaTM:
	.string "É a TUMBA DE PEDRAS. Acerta o\n"
	.string "alvo e ainda deixa ele mais\l"
	.string "lento.\p"
	.string "Na caverna da montanha mora o\n"
	.string "MAPINGUARI. Com essa insígnia,\l"
	.string "ele vai te respeitar.$"

FolcloreItapua_Gym_Text_LiderDepois:
	.string "A pedra aguenta tudo. Seja\n"
	.string "como ela.$"

FolcloreItapua_Gym_EventScript_Guia::
	msgbox FolcloreItapua_Gym_Text_Guia, MSGBOX_NPC
	end

FolcloreItapua_Gym_Text_Guia:
	.string "E aí, {PLAYER}! O BENTO usa\n"
	.string "Pokémon de PEDRA.\p"
	.string "ÁGUA, PLANTA, LUTA e AÇO\n"
	.string "quebram essas rochas!$"

FolcloreItapua_Gym_EventScript_Mineiro::
	trainerbattle_single TRAINER_DECLAN, FolcloreItapua_Gym_Text_MineiroIntro, FolcloreItapua_Gym_Text_MineiroDerrota
	msgbox FolcloreItapua_Gym_Text_MineiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreItapua_Gym_Text_MineiroIntro:
	.string "Pedra que rola não cria musgo!\n"
	.string "Nem eu!$"

FolcloreItapua_Gym_Text_MineiroDerrota:
	.string "Rolei...$"

FolcloreItapua_Gym_Text_MineiroDepois:
	.string "O BENTO nunca recua.$"

FolcloreItapua_Gym_EventScript_Escultora::
	trainerbattle_single TRAINER_ZANDER, FolcloreItapua_Gym_Text_EscultoraIntro, FolcloreItapua_Gym_Text_EscultoraDerrota
	msgbox FolcloreItapua_Gym_Text_EscultoraDepois, MSGBOX_AUTOCLOSE
	end

FolcloreItapua_Gym_Text_EscultoraIntro:
	.string "Esculpo estátuas. E derrotas!$"

FolcloreItapua_Gym_Text_EscultoraDerrota:
	.string "Quebrou a estátua!$"

FolcloreItapua_Gym_Text_EscultoraDepois:
	.string "Siga pelos corredores escuros.$"

FolcloreItapua_Gym_EventScript_Pedreiro::
	trainerbattle_single TRAINER_LEAH, FolcloreItapua_Gym_Text_PedreiroIntro, FolcloreItapua_Gym_Text_PedreiroDerrota
	msgbox FolcloreItapua_Gym_Text_PedreiroDepois, MSGBOX_AUTOCLOSE
	end

FolcloreItapua_Gym_Text_PedreiroIntro:
	.string "Último antes do mestre! Segura\n"
	.string "essa!$"

FolcloreItapua_Gym_Text_PedreiroDerrota:
	.string "Desabei!$"

FolcloreItapua_Gym_Text_PedreiroDepois:
	.string "Boa sorte com o BENTO.$"
