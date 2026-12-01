#include "stdafx.h"
#include "coop_chat.h"
#include "xrUICore/UIXmlInit.h"
#include "xrNetServer/coop/coop_bridge.h"
#include "Level.h"
#include "Actor.h"
#include "xrEngine/xr_input.h"

namespace coop
{
    CUIChatWindow::CUIChatWindow() : m_pBackground(nullptr), m_pInput(nullptr), m_pHistory(nullptr), m_bOpen(false)
    {
    }

    CUIChatWindow::~CUIChatWindow()
    {
    }

    void CUIChatWindow::Init()
    {
        Frect rect;
        rect.set(10.f, 10.f, 410.f, 210.f);
        SetWndRect(rect);

        m_pBackground = xr_new<CUIStatic>();
        Frect bgRect; bgRect.set(0.f, 0.f, 400.f, 200.f);
        m_pBackground->SetWndRect(bgRect);
        m_pBackground->SetAutoDelete(true);
        AttachChild(m_pBackground);

        m_pHistory = xr_new<CUIListWnd>();
        Frect histRect; histRect.set(10.f, 10.f, 390.f, 150.f);
        m_pHistory->SetWndRect(histRect);
        m_pHistory->SetAutoDelete(true);
        AttachChild(m_pHistory);

        m_pInput = xr_new<CUIEditBox>();
        Frect inputRect; inputRect.set(10.f, 160.f, 390.f, 190.f);
        m_pInput->SetWndRect(inputRect);
        m_pInput->InitCustomEdit(Fvector2().set(10.f, 160.f), Fvector2().set(380.f, 30.f));
        m_pInput->SetAutoDelete(true);
        AttachChild(m_pInput);

        Show(false);
    }

    void CUIChatWindow::Update()
    {
        // Check for new messages from bridge.
        pcstr chat = BridgeLastChat();
        if (chat && strlen(chat) > 0)
        {
            AddMessage("Player", chat);
        }
    }

    void CUIChatWindow::Show(bool show)
    {
        m_bOpen = show;
        CUIWindow::Show(show);
        if (show && m_pInput)
            m_pInput->CaptureFocus(true);
    }

    void CUIChatWindow::AddMessage(const char* sender, const char* text)
    {
        if (!m_pHistory) return;
        char buf[512];
        xr_sprintf(buf, "%s: %s", sender, text);
        m_pHistory->AddItem(buf);
    }

    void CUIChatWindow::Send()
    {
        if (!m_pInput) return;
        pcstr text = m_pInput->GetText();
        if (text && strlen(text) > 0)
        {
            BridgeSay(text);
            m_pInput->SetText("");
            Show(false);
        }
    }
} // namespace coop
