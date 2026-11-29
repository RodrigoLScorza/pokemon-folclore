@ Pokémon: Folclore — Usina da Serra, tomada pelo Corpo-Seco.
@ Segunda batalha contra a Vânia e primeiro encontro com o Doutor Vaz.

FolcloreUsina_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreUsina_OnTransition
	.byte 0

FolcloreUsina_OnTransition:
	setflag FLAG_HIDE_FOLCLORE_VAZ_USINA
	end

FolcloreUsina_EventScript_Recruta1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, FolcloreUsina_Text_R1Intro, FolcloreUsina_Text_R1Derrota
	msgbox FolcloreUsina_Text_R1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreUsina_EventScript_Recruta2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, FolcloreUsina_Text_R2Intro, FolcloreUsina_Text_R2Derrota
	msgbox FolcloreUsina_Text_R2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreUsina_EventScript_Recruta3::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, FolcloreUsina_Text_R3Intro, FolcloreUsina_Text_R3Derrota
	msgbox FolcloreUsina_Text_R3Depois, MSGBOX_AUTOCLOSE
	end

FolcloreUsina_EventScript_Tecnico::
	msgbox FolcloreUsina_Text_Tecnico, MSGBOX_NPC
	end

FolcloreUsina_EventScript_Item::
	finditem ITEM_ULTRA_BALL
	end

FolcloreUsina_EventScript_Vania::
	lock
	faceplayer
	msgbox FolcloreUsina_Text_VaniaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_SHELLY_SEAFLOOR_CAVERN, FolcloreUsina_Text_VaniaDerrota
	msgbox FolcloreUsina_Text_VaniaDepois, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_FOLCLORE_VAZ_USINA
	addobject LOCALID_FOLCLORE_VAZ_USINA
	applymovement LOCALID_FOLCLORE_VAZ_USINA, FolcloreUsina_Movement_VazChega
	waitmovement 0
	applymovement LOCALID_FOLCLORE_VANIA_USINA, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	msgbox FolcloreUsina_Text_Vaz, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_VAZ_USINA
	removeobject LOCALID_FOLCLORE_VANIA_USINA
	setflag FLAG_HIDE_FOLCLORE_VAZ_USINA
	setflag FLAG_FOLCLORE_USINA_OK
	addvar VAR_FOLCLORE_PROGRESS, 1
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreUsina_Text_Depois, MSGBOX_DEFAULT
	release
	end

FolcloreUsina_Movement_VazChega:
	walk_right
	walk_right
	walk_right
	walk_right
	face_right
	step_end

FolcloreUsina_Text_Tecnico:
	.string "Eles me trancaram aqui!\p"
	.string "A máquina deles está no gerador,\n"
	.string "lá no fundo. Ela guarda energia\l"
	.string "como uma bateria gigante...\p"
	.string "Pra que alguém precisaria de\n"
	.string "tanta energia assim?$"

FolcloreUsina_Text_VaniaIntro:
	.string "VÂNIA: De novo você, estagiário?\p"
	.string "Lá no cerrado foi sorte. Aqui a\n"
	.string "máquina já está quase cheia.\p"
	.string "Não vou deixar você estragar o\n"
	.string "plano do chefe!$"

FolcloreUsina_Text_VaniaDerrota:
	.string "Não... de novo não!$"

FolcloreUsina_Text_VaniaDepois:
	.string "VÂNIA: Tanto faz. O chefe já\n"
	.string "chegou.$"

FolcloreUsina_Text_Vaz:
	.string "???: Então este é o famoso\n"
	.string "estagiário da SCORZA.\p"
	.string "Sou o DOUTOR VAZ. Antes de você\n"
	.string "nascer, eu pesquisava lendas na\l"
	.string "SCORZA CORPORATION.\p"
	.string "Eles tinham medo do que eu\n"
	.string "descobri. Me mandaram embora.\p"
	.string "Mas eu continuo sabendo de tudo\n"
	.string "que acontece lá dentro. Tenho\l"
	.string "amigos na empresa, sabe?\p"
	.string "A energia desta serra já está na\n"
	.string "minha máquina. Com ela, nenhum\l"
	.string "lendário de Pindorama vai escapar.\p"
	.string "Vamos, VÂNIA. Já temos o que\n"
	.string "viemos buscar.$"

FolcloreUsina_Text_Depois:
	.string "O CORPO-SECO foi embora levando a\n"
	.string "máquina carregada...\p"
	.string "Um espião dentro da SCORZA?\n"
	.string "Melhor contar isso pro pessoal da\l"
	.string "empresa assim que der.$"

FolcloreUsina_Text_R1Intro:
	.string "Intruso na usina! Alerta!$"

FolcloreUsina_Text_R1Derrota:
	.string "Curto-circuito!$"

FolcloreUsina_Text_R1Depois:
	.string "A VÂNIA tá lá no gerador. Ela vai\n"
	.string "acabar com você.$"

FolcloreUsina_Text_R2Intro:
	.string "Essa usina agora é do CORPO-SECO!$"

FolcloreUsina_Text_R2Derrota:
	.string "Deu ruim...$"

FolcloreUsina_Text_R2Depois:
	.string "O chefe disse que um lendário\n"
	.string "dorme nesta serra.$"

FolcloreUsina_Text_R3Intro:
	.string "Sala de controle é área restrita!$"

FolcloreUsina_Text_R3Derrota:
	.string "Restrita pra mim, pelo visto.$"

FolcloreUsina_Text_R3Depois:
	.string "Desliguei as luzes de emergência.\n"
	.string "Ninguém vai saber que a gente\l"
	.string "esteve aqui.$"
@ --- pós-jogo ---
FolcloreUsina_EventScript_Lacrado::
	msgbox FolcloreUsina_Text_Lacrado, MSGBOX_NPC
	end

FolcloreUsina_Text_Lacrado:
	.string "Esta escada desce pra uma\n"
	.string "parte da usina que ninguém\l"
	.string "conhece.\p"
	.string "Está lacrada. Só a SCORZA pode\n"
	.string "abrir, depois que a LIGA tiver\l"
	.string "um novo campeão.$"
