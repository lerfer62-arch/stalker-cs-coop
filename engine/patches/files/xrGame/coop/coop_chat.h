#pragma once

#include "xrUICore/UIWindow.h"
#include "xrUICore/UIStatic.h"
#include "xrUICore/UIEditBox.h"
#include "xrUICore/UIListWnd.h"

namespace coop
{
    // Simple in-game chat window. Toggled by Enter key.
    class CUIChatWindow : public CUIWindow
    {
    public:
        CUIChatWindow();
        virtual ~CUIChatWindow();

        virtual void Init();
        virtual void Update();
        virtual void Show(bool show);

        // Called when a new message arrives (from bridge).
        void AddMessage(const char* sender, const char* text);

        // Sends current input.
        void Send();

        bool IsOpen() const { return m_bOpen; }

    private:
        CUIStatic* m_pBackground;
        CUIEditBox* m_pInput;
        CUIListWnd* m_pHistory;
        bool m_bOpen;

        void OnSend(CUIWindow* pWnd, void* pData);
    };
} // namespace coop
