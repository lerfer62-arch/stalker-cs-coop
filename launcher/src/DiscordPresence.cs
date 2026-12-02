using System;
using System.IO;
using DiscordRPC;

namespace ClearSkyCoop.Launcher
{
    public static class DiscordPresence
    {
        private const string AppId = "1577356899161219144";
        private static DiscordRpcClient _client;
        private static bool _initialized;
        private static string _currentTab = "Home";
        private static readonly Timestamps StartTime = Timestamps.Now;

        private static void Log(string message)
        {
            if (Environment.GetEnvironmentVariable("CSCOOP_RPC_DEBUG") != "1") return;
            try
            {
                File.AppendAllText(Path.Combine(Path.GetTempPath(), "coop_rpc.log"),
                    DateTime.Now.ToString("HH:mm:ss") + " " + message + "\r\n");
            }
            catch { }
        }

        public static void Initialize()
        {
            if (_initialized) return;
            _initialized = true;

            try
            {
                _client = new DiscordRpcClient(AppId);
                _client.SkipIdenticalPresence = false;
                bool ok = _client.Initialize();
                Log("Initialize() = " + ok);
                SetPresence();
            }
            catch (Exception ex)
            {
                Log("Initialize failed: " + ex);
            }
        }

        public static void SetTab(string tab)
        {
            _currentTab = string.IsNullOrEmpty(tab) ? "Home" : tab;
            SetPresence();
        }

        private static void SetPresence()
        {
            try
            {
                if (_client == null || !_client.IsInitialized) return;

                _client.SetPresence(new RichPresence
                {
                    Details = "S.T.A.L.K.E.R. CS CO-OP",
                    State = _currentTab,
                    Timestamps = StartTime,
                    Assets = new Assets
                    {
                        LargeImageKey = "icon",
                        LargeImageText = "S.T.A.L.K.E.R. Clear Sky Co-op"
                    }
                });
                Log("Presence set: " + _currentTab);
            }
            catch (Exception ex)
            {
                Log("SetPresence failed: " + ex);
            }
        }

        public static void Shutdown()
        {
            try
            {
                if (_client != null)
                {
                    _client.ClearPresence();
                    _client.Dispose();
                }
            }
            catch { }
            _client = null;
            _initialized = false;
        }
    }
}
