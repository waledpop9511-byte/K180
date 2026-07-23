using System;
using System.IO;
using System.Reflection;
using System.Text;
using Newtonsoft.Json;
using NLog;

namespace Phoenix.Persistence
{
    public class JsonSerializationHelper
    {
        private static readonly Logger Logger;
        private static readonly JsonSerializerSettings DefaultSettings;

        static JsonSerializationHelper()
        {
            Logger = LogManager.GetCurrentClassLogger();
            DefaultSettings =
                new JsonSerializerSettings()
                {
                    Formatting = Formatting.Indented,
                    TypeNameHandling = TypeNameHandling.None,
                };
        }

        public static bool IsJsonObject<T>() =>
           typeof(T).GetCustomAttribute<JsonObjectAttribute>() != default;

        public static bool TrySerialize<T>(
            out string result, in T obj, JsonSerializerSettings settings = default
            )
        {
            result = default;
            settings ??= DefaultSettings;

            if (!IsJsonObject<T>())
                return false;

            try
            {
                result = JsonConvert.SerializeObject(obj, settings);
            }
            catch (JsonSerializationException serializationEx)
            {
                Logger.Error(
                    "Json serialization failed [source: {0}, line: {1}, line pos: {2}]",
                    serializationEx.Source, serializationEx.LineNumber, serializationEx.LinePosition);
                return false;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Unknown JSON serialization exception.");
                return false;
            }

            return true;
        }


        public static bool TryDeserialize<T>(
            out T result, string json, JsonSerializerSettings settings = default
            )
        {
            result = default;
            settings ??= DefaultSettings;

            if (!IsJsonObject<T>())
                return false;

            try
            {
                result = JsonConvert.DeserializeObject<T>(json, settings);
            }
            catch (JsonSerializationException serializationEx)
            {
                Logger.Error(
                    "Json deserialization failed [source: {0}, line: {1}, line pos: {2}]",
                  serializationEx.Source, serializationEx.LineNumber, serializationEx.LinePosition);
                return false;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Unknown json deserialization exception.");
                return false;
            }

            return true;
        }

        public static bool TrySerializeToFile<T>(
            in T obj, string path, JsonSerializerSettings settings = default, Encoding encoding = default
            )
        {
            settings ??= DefaultSettings;
            encoding ??= Encoding.Default;

            if (!IsJsonObject<T>())
                return false;

            if (!TrySerialize<T>(out string json, obj, settings))
                return false;

            try
            {
                File.WriteAllText(path, json, encoding);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to write jsong string to file.");
                return false;
            }

            return true;
        }


        public static bool TryDeserializeFromFile<T>(
            out T result, string path, JsonSerializerSettings settings = default, Encoding encoding = default
            )
        {
            result = default;
            settings ??= DefaultSettings;
            encoding ??= Encoding.Default;

            if (!IsJsonObject<T>())
                return false;

            string fileContents;

            try
            {
                fileContents = File.ReadAllText(path, encoding);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read json from file.");
                return false;
            }

            return TryDeserialize<T>(out result, fileContents, settings);
        }
    }
}
