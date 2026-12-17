#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "axmol.h"

/**
@brief    The axmol Application.

The reason for implement as private inheritance is to hide some interface call by Director.
*/
class AppDelegate : private ax::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    virtual void initGfxContextAttrs() override;

    /**
    @brief    Implement Director and Scene init code here.
    @return true    Initialize success, app continue.
    @return false   Initialize failed, app terminate.
    */
    virtual bool applicationDidFinishLaunching() override;

    /**
    @brief  The function be called when the application enter background
    */
    virtual void applicationDidEnterBackground() override;

    /**
    @brief  The function be called when the application enter foreground
    */
    virtual void applicationWillEnterForeground() override;
};

#endif // _APP_DELEGATE_H_
