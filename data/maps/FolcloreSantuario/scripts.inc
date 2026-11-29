@ Pokémon: Folclore — Santuário da Iara: ataque final do Corpo-Seco, Doutor Vaz, Iara e a 3ª viagem do Celebi.

FolcloreSantuario_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolcloreSantuario_OnTransition
	.byte 0

FolcloreSantuario_OnTransition:
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	end

FolcloreSantuario_EventScript_Recruta1::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_4, FolcloreSantuario_Text_Recruta1Intro, FolcloreSantuario_Text_Recruta1Derrota
	msgbox FolcloreSantuario_Text_Recruta1Depois, MSGBOX_AUTOCLOSE
	end

FolcloreSantuario_Text_Recruta1Intro:
	.string "Você não vai estragar o grande\n"
	.string "dia do chefe!$"

FolcloreSantuario_Text_Recruta1Derrota:
	.string "Estraguei eu...$"

FolcloreSantuario_Text_Recruta1Depois:
	.string "O altar fica no alto. O chefe\n"
	.string "está lá.$"

FolcloreSantuario_EventScript_Recruta2::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, FolcloreSantuario_Text_Recruta2Intro, FolcloreSantuario_Text_Recruta2Derrota
	msgbox FolcloreSantuario_Text_Recruta2Depois, MSGBOX_AUTOCLOSE
	end

FolcloreSantuario_Text_Recruta2Intro:
	.string "A IARA vai ser nossa!$"

FolcloreSantuario_Text_Recruta2Derrota:
	.string "Não vai...$"

FolcloreSantuario_Text_Recruta2Depois:
	.string "O chefe trouxe a jaula da\n"
	.string "usina.$"

FolcloreSantuario_EventScript_Vaz::
	lockall
	goto_if_set FLAG_FOLCLORE_SANTUARIO_OK, FolcloreSantuario_EventScript_Fim
	msgbox FolcloreSantuario_Text_VaniaIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_TABITHA_MOSSDEEP, FolcloreSantuario_Text_VaniaDerrota
	msgbox FolcloreSantuario_Text_VazIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ARCHIE, FolcloreSantuario_Text_VazDerrota
	msgbox FolcloreSantuario_Text_VazDepois, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_VAZ
	removeobject LOCALID_FOLCLORE_VANIA
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreSantuario_Text_IaraLivre, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SUICUNE, 52
	playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_IARA
	fadescreen FADE_FROM_BLACK
	clearflag FLAG_HIDE_FOLCLORE_PASSADO
	addobject LOCALID_FOLCLORE_CELEBI_SANT
	playmoncry SPECIES_CELEBI, CRY_MODE_NORMAL
	msgbox FolcloreSantuario_Text_CelebiChega, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	msgbox FolcloreSantuario_Text_Passado, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_FROM_WHITE
	msgbox FolcloreSantuario_Text_CelebiVolta, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_CELEBI, 52
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_FOLCLORE_CELEBI_SANT
	setflag FLAG_HIDE_FOLCLORE_PASSADO
	setflag FLAG_FOLCLORE_SANTUARIO_OK
	setvar VAR_FOLCLORE_CELEBI, 3
	addvar VAR_FOLCLORE_PROGRESS, 2
	fadescreen FADE_FROM_BLACK
	msgbox FolcloreSantuario_Text_Fim, MSGBOX_DEFAULT
FolcloreSantuario_EventScript_Fim::
	releaseall
	end

FolcloreSantuario_Text_VaniaIntro:
	.string "VÂNIA: Chegou tarde,\n"
	.string "estagiário! A IARA já está\l"
	.string "presa na jaula!\p"
	.string "Desta vez eu não perco!$"

FolcloreSantuario_Text_VaniaDerrota:
	.string "Três vezes... não é possível!$"

FolcloreSantuario_Text_VazIntro:
	.string "DOUTOR VAZ: Então você chegou\n"
	.string "até aqui.\p"
	.string "A SCORZA me jogou fora. Agora,\n"
	.string "com CELEBI, IARA e BOITATÁ, eu\l"
	.string "controlaria o tempo, as águas\l"
	.string "e o fogo.\p"
	.string "Pindorama inteira ia ter que\n"
	.string "me ouvir!\p"
	.string "Você me tirou o BOITATÁ. Não\n"
	.string "vai tirar a IARA!$"

FolcloreSantuario_Text_VazDerrota:
	.string "Impossível... vencido por um\n"
	.string "estagiário!$"

FolcloreSantuario_Text_VazDepois:
	.string "DOUTOR VAZ: ...O OTÁVIO foi\n"
	.string "descoberto, a máquina quebrou,\l"
	.string "meus recrutas fugiram.\p"
	.string "Talvez... a mata não fosse\n"
	.string "minha pra controlar.\p"
	.string "Fique com a IARA, garoto. Ela\n"
	.string "escolheu você.$"

FolcloreSantuario_Text_IaraLivre:
	.string "A jaula se abre. A IARA,\n"
	.string "livre, encara você com olhos\l"
	.string "de água...$"

FolcloreSantuario_Text_CelebiChega:
	.string "Um brilho verde enche o\n"
	.string "santuário. É o CELEBI!\p"
	.string "Ele toca a sua mão...$"

FolcloreSantuario_Text_Passado:
	.string "Você está na mata de muitos\n"
	.string "anos atrás. Ela está queimada\l"
	.string "e vazia.\p"
	.string "O CURUPIRA, com os pés virados\n"
	.string "pra trás, planta semente por\l"
	.string "semente.\p"
	.string "Você ajuda. Uma árvore, duas,\n"
	.string "cem... A mata volta a ficar\l"
	.string "verde.$"

FolcloreSantuario_Text_CelebiVolta:
	.string "O brilho some e você volta ao\n"
	.string "santuário. A floresta ao redor\l"
	.string "está mais viva que nunca.\p"
	.string "O CELEBI quer ver se você é\n"
	.string "forte o bastante pra viajar\l"
	.string "com ele!$"

FolcloreSantuario_Text_Fim:
	.string "O CORPO-SECO acabou. CELEBI,\n"
	.string "IARA e BOITATÁ estão a salvo.\p"
	.string "O caminho pro PLANALTO DAS\n"
	.string "LENDAS está livre. A LIGA\l"
	.string "espera por você!$"

FolcloreSantuario_EventScript_Bloqueio::
	msgbox FolcloreSantuario_Text_Bloqueio, MSGBOX_NPC
	end

FolcloreSantuario_Text_Bloqueio:
	.string "Ninguém sai! Ordem do DOUTOR\n"
	.string "VAZ!$"
