using System.Text;

namespace Phoenix.Shared.Extensions
{
    public static class StringBuilderExtensions
    {
        //Is it just me who sees them pink color ? :D
        public const string CommentLine = "*******************************************************";

        public static void AppendCommentLine(this StringBuilder sb) =>
            sb.AppendLine(CommentLine);
    }
}
