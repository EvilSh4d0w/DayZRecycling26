modded class ChatInputMenu
{
	override bool OnChange(Widget w, int x, int y, bool finished)
	{
		if (finished && m_edit_box)
		{
			string fullMessage = m_edit_box.GetText();

			if (DZR26_IgCDiscordConfig.IsClientP2PEnabled() && fullMessage.Length() > DZR26_IgCDiscordConfig.GetClientP2PPrefix().Length() && fullMessage.Substring(0, DZR26_IgCDiscordConfig.GetClientP2PPrefix().Length()) == DZR26_IgCDiscordConfig.GetClientP2PPrefix())
				DZR26_IgCDiscordClient.Send(fullMessage);
			else if (DZR26_IgCDiscordConfig.IsClientACEnabled() && fullMessage.Length() > DZR26_IgCDiscordConfig.GetClientACPrefix().Length() && fullMessage.Substring(0, DZR26_IgCDiscordConfig.GetClientACPrefix().Length()) == DZR26_IgCDiscordConfig.GetClientACPrefix())
				DZR26_IgCDiscordClient.Send(fullMessage);
			else if (DZR26_IgCDiscordConfig.IsClientCatchallEnabled())
				DZR26_IgCDiscordClient.Send(fullMessage);
		}

		return super.OnChange(w, x, y, finished);
	}
}

class DZR26_IgCDiscordClient
{
	static void Send(string fullMessage)
	{
		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player)
			return;

		if (GetGame().IsServer())
		{
			DZR26_IgCDiscordServer.HandleMessage(player, player.GetIdentity(), fullMessage);
			return;
		}

		ScriptRPC rpc = new ScriptRPC();
		rpc.Write(fullMessage);
		rpc.Send(player, DZR26_IgCDiscordConfig.MESSAGE_RPC, true, null);
	}
}
