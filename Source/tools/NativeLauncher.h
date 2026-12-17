#ifndef __mikumoburst__NativeLauncher__
#define __mikumoburst__NativeLauncher__

/**
 *  外部ページ（X への投稿画面、お知らせページ）を開く
 */
class NativeLauncher
{
public:
    static void openTweetDialog(const char* tweet);
    static void openUrl(const char* url);
};

#endif /* defined(__mikumoburst__NativeLauncher__) */
