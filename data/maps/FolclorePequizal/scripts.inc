@ Pokémon: Folclore — Pequizal (cerrado), cidade do ginásio 3 (Inseto, líder Tião).

FolclorePequizal_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FolclorePequizal_OnTransition
	.byte 0

FolclorePequizal_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	end

FolclorePequizal_EventScript_Contador::
	msgbox FolclorePequizal_Text_Contador, MSGBOX_NPC
	end

FolclorePequizal_EventScript_Mulher::
	msgbox FolclorePequizal_Text_Mulher, MSGBOX_NPC
	end

FolclorePequizal_EventScript_Menino::
	msgbox FolclorePequizal_Text_Menino, MSGBOX_NPC
	end

FolclorePequizal_EventScript_Guarda::
	msgbox FolclorePequizal_Text_Guarda, MSGBOX_NPC
	end

FolclorePequizal_EventScript_Placa::
	msgbox FolclorePequizal_Text_Placa, MSGBOX_SIGN
	end

FolclorePequizal_EventScript_PlacaGinasio::
	msgbox FolclorePequizal_Text_PlacaGinasio, MSGBOX_SIGN
	end

FolclorePequizal_EventScript_PortaFechada::
	msgbox FolclorePequizal_Text_PortaFechada, MSGBOX_SIGN
	end

FolclorePequizal_Text_Contador:
	.string "Já ouviu falar da CAIPORA?\p"
	.string "Ela protege os bichos do cerrado.\n"
	.string "Caçador que entra na mata sem\l"
	.string "pedir licença se perde e não volta!\p"
	.string "Dizem que os três guardiões da\n"
	.string "mata andam com ela... Mas só\l"
	.string "aparecem pra quem venceu a LIGA.$"

FolclorePequizal_Text_Mulher:
	.string "Aqui no PEQUIZAL a gente vive do\n"
	.string "pequi. Cuidado com o caroço, que\l"
	.string "tem espinho!$"

FolclorePequizal_Text_Menino:
	.string "O TIÃO é o líder do ginásio.\n"
	.string "Ele usa Pokémon inseto.\p"
	.string "Pokémon de FOGO e VOADOR dão\n"
	.string "conta deles!$"

FolclorePequizal_Text_Guarda:
	.string "Uns homens de roupa escura estão\n"
	.string "acampados no cerrado, ao sul.\p"
	.string "Só deixo passar quem tiver a\n"
	.string "INSÍGNIA do TIÃO.$"

FolclorePequizal_Text_Placa:
	.string "PEQUIZAL\n"
	.string "O coração do cerrado.$"

FolclorePequizal_Text_PlacaGinasio:
	.string "GINÁSIO POKéMON DO PEQUIZAL\n"
	.string "Líder: TIÃO, o mestre dos insetos!$"

FolclorePequizal_Text_PortaFechada:
	.string "A porta está trancada.$"
