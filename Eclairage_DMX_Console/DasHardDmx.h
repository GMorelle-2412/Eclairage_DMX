// DasHardDmx.h - Encapsulation de DasHard2006.dll (interface DMX USB)
//
// Header-only, C++11, Windows uniquement, sans dependance a Qt/VCL/MFC :
// utilisable tel quel avec Visual Studio, Qt 6 (MSVC ou MinGW), C++ Builder.
//
// ATTENTION : DasHard2006.dll est une DLL 32 bits (x86). Le projet DOIT etre
// compile en 32 bits (Win32 / x86), sinon LoadLibrary echoue (erreur 193).
//
// Utilisation :
//     DasHardDmx dmx;                       // charge DasHard2006.dll
//     if (dmx.open()) {                     // DHC_INIT + DHC_OPEN
//         dmx.setChannel(1, 255);           // canal 1 a fond
//         dmx.send();                       // a appeler periodiquement (timer)
//     }
//     // fermeture + liberation automatiques dans le destructeur
#ifndef DASHARDDMX_H
#define DASHARDDMX_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <cstring>
#include <mutex>
#include <string>

#include "DasHard.h"   // codes DHC_* / DHE_* (necessite WORD de windows.h)

class DasHardDmx
{
public:
    // Convention d'appel __cdecl (defaut C++ Builder, comme le code d'origine).
    typedef int(__cdecl* CommandFn)(int, int, unsigned char*);

    CommandFn m_cmd = nullptr;

    

    // Taille du bloc envoye a la DLL (comme dans le code C++ Builder d'origine).
    // Index 0 = start code (0), index n = canal DMX n.
    static const int BLOCK_SIZE = 512;

    unsigned char   m_block[BLOCK_SIZE];

    explicit DasHardDmx(const wchar_t* dllPath = L"DasHard2006.dll")
    {
        std::memset(m_block, 0, sizeof(m_block));
        load(dllPath);
    }

    ~DasHardDmx() { unload(); }

    DasHardDmx(const DasHardDmx&) = delete;
    DasHardDmx& operator=(const DasHardDmx&) = delete;

    // ---- Chargement de la DLL ------------------------------------------
    bool load(const wchar_t* dllPath = L"DasHard2006.dll")
    {
        if (m_dll) return true;
        m_dll = ::LoadLibraryW(dllPath);
        if (!m_dll) {
            m_lastError = "LoadLibrary a echoue (code " + std::to_string(::GetLastError())
                        + "). Code 193 = projet compile en 64 bits : utiliser x86/Win32. "
                          "Code 126 = DasHard2006.dll introuvable.";
            return false;
        }
        m_cmd = reinterpret_cast<CommandFn>(::GetProcAddress(m_dll, "DasUsbCommand"));
        if (!m_cmd) {
            m_lastError = "Fonction DasUsbCommand introuvable dans la DLL";
            ::FreeLibrary(m_dll);
            m_dll = nullptr;
            return false;
        }
        return true;
    }

    bool isLoaded() const { return m_cmd != nullptr; }
    bool isOpen()   const { return m_open; }
    int  version()  const { return m_version; }
    const std::string& lastError() const { return m_lastError; }

    // ---- Connexion a l'interface USB -----------------------------------
    // Retourne true si l'interface est connectee.
    bool open()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_cmd) return false;
        if (m_open) return true;

        m_version = m_cmd(DHC_INIT, 0, nullptr);    // retourne la version de la DLL
        int r = m_cmd(DHC_OPEN, 0, nullptr);        // DHE_OK (1) si USB connecte
        if (r == DHE_OK || r == DHE_ERROR_ALREADYOPEN) {
            m_open = true;
            return true;
        }
        m_lastError = "DHC_OPEN a retourne " + std::to_string(r) + " (interface USB absente ?)";
        m_cmd(DHC_EXIT, 0, nullptr);
        return false;
    }

    void close()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_cmd && m_open) {
            m_cmd(DHC_CLOSE, 0, nullptr);
            m_cmd(DHC_EXIT, 0, nullptr);
        }
        m_open = false;
    }

    // ---- Trame DMX ------------------------------------------------------
    // channel : 1..BLOCK_SIZE-1 (l'index 0 est le start code, non modifiable ici)
    bool setChannel(int channel, unsigned char value)
    {
        if (channel < 1 || channel >= BLOCK_SIZE) return false;
        std::lock_guard<std::mutex> lock(m_mutex);
        m_block[channel - 1] = value;
        return true;
    }

    unsigned char channel(int channel) const
    {
        if (channel < 1 || channel >= BLOCK_SIZE) return 0;
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_block[channel - 1];
    }

    // Ecrit plusieurs canaux consecutifs a partir de firstChannel.
    bool setChannels(int firstChannel, const unsigned char* values, int count)
    {
        if (!values || firstChannel < 1 || count < 0 || firstChannel + count > BLOCK_SIZE)
            return false;
        std::lock_guard<std::mutex> lock(m_mutex);
        std::memcpy(m_block + firstChannel - 1, values, count);
        return true;
    }

    // Met tous les canaux a 0 (n'envoie rien : appeler send() ensuite).
    void clear()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::memset(m_block, 0, sizeof(m_block));
    }

    // Envoie la trame courante. A appeler regulierement (QTimer, SetTimer, thread...).
    bool send()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_cmd || !m_open) return false;
        return m_cmd(DHC_DMXOUT, BLOCK_SIZE, m_block) > 0;
    }

    // Tout a 0 et envoi immediat.
    bool blackout()
    {
        clear();
        return send();
    }

    // Acces direct a la commande DLL pour les autres DHC_* (PORTREAD, SERIAL...).
    int command(int cmd, int param, unsigned char* data)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_cmd ? m_cmd(cmd, param, data) : DHE_ERROR_NOTOPEN;
    }

private:
    void unload()
    {
        close();
        if (m_dll) {
            ::FreeLibrary(m_dll);
            m_dll = nullptr;
        }
        m_cmd = nullptr;
    }

    

    HMODULE         m_dll     = nullptr;
    bool            m_open    = false;
    int             m_version = 0;
    std::string     m_lastError;
    
    mutable std::mutex m_mutex;
};

#endif // DASHARDDMX_H
