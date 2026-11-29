@ Pokémon: Folclore — casa da Dona Cida, vizinha do protagonista.

FolcloreCasaCida_MapScripts::
	.byte 0

FolcloreCasaCida_EventScript_Cida::
	msgbox FolcloreCasaCida_Text_Cida, MSGBOX_NPC
	end

FolcloreCasaCida_EventScript_Neta::
	msgbox FolcloreCasaCida_Text_Neta, MSGBOX_NPC
	end

FolcloreCasaCida_Text_Cida:
	.string "DONA CIDA: Ô, {PLAYER}! Seu pai não\n"
	.string "para de falar do seu estágio na\l"
	.string "SCORZA. Ele tá todo orgulhoso!$"

FolcloreCasaCida_Text_Neta:
	.string "A vovó faz o melhor bolo de fubá\n"
	.string "da VILA AURORA!$"
