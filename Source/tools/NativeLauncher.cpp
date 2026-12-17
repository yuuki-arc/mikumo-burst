#include "tools/NativeLauncher.h"
#include "axmol.h"

USING_NS_AX;

void NativeLauncher::openTweetDialog(const char* tweet)
{
    // X (旧Twitter) の投稿画面をブラウザで開く
    std::string url = "https://x.com/intent/post?text=" + utils::urlEncode(tweet);
    Application::getInstance()->openURL(url);
}

void NativeLauncher::openUrl(const char* url)
{
    Application::getInstance()->openURL(url);
}
