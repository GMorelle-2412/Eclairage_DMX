//*********************************************************************************************
//* Programme : DasHardDmx.h                                                  Date : 29/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 10/12/2026
//*
//* Programmeurs : Geoffrey MORELLE                                              Classe : CIEL2
//*                Baptiste REMOND
//*--------------------------------------------------------------------------------------------
//* But : Déclare et définit la classe DasHardDmx, utilisant DasHard2006.dll pour piloter
//*       la carte DMX USB.
//* Programmes associés : DasHard.h
//*********************************************************************************************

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

    //---------------------------------------------------------------------------------------------
    //* Constructeur DasHardDmx : met la trame à 0 et charge la DLL
    //* Paramètres :
    //*  - const wchar_t* dllPath : chemin de la DLL
    //*
    //* Valeur de retour : aucune (constructeur).
    //---------------------------------------------------------------------------------------------
    explicit DasHardDmx(const wchar_t* dllPath = L"DasHard2006.dll")
    {
        std::memset(m_block, 0, sizeof(m_block));
        load(dllPath);
    }

    //---------------------------------------------------------------------------------------------
    //* Destructeur ~DasHardDmx : ferme l'interface et libère la DLL
    //* Paramètres : aucun
    //*
    //* Valeur de retour : aucune (destructeur).
    //---------------------------------------------------------------------------------------------
    ~DasHardDmx() { unload(); }

    DasHardDmx(const DasHardDmx&) = delete;
    DasHardDmx& operator=(const DasHardDmx&) = delete;

    // ---- Chargement de la DLL ------------------------------------------

    //---------------------------------------------------------------------------------------------
    //* Fonction load : charge la DLL et récupère la fonction DasUsbCommand
    //* Paramètres :
    //*  - const wchar_t* dllPath : chemin de la DLL
    //*
    //* Valeur de retour : bool, true si la DLL est chargée, false sinon.
    //---------------------------------------------------------------------------------------------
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

    //---------------------------------------------------------------------------------------------
    //* Fonction isLoaded : indique si la DLL est chargée
    //* Paramètres : aucun
    //*
    //* Valeur de retour : bool, true si la DLL est chargée, false sinon.
    //---------------------------------------------------------------------------------------------
    bool isLoaded() const { return m_cmd != nullptr; }

    //---------------------------------------------------------------------------------------------
    //* Fonction isOpen : indique si l'interface USB est ouverte
    //* Paramètres : aucun
    //*
    //* Valeur de retour : bool, true si l'interface est ouverte, false sinon.
    //---------------------------------------------------------------------------------------------
    bool isOpen()   const { return m_open; }

    //---------------------------------------------------------------------------------------------
    //* Fonction version : renvoie la version de la DLL
    //* Paramètres : aucun
    //*
    //* Valeur de retour : int, la version lue par open(), 0 avant cet appel.
    //---------------------------------------------------------------------------------------------
    int  version()  const { return m_version; }

    //---------------------------------------------------------------------------------------------
    //* Fonction lastError : renvoie le dernier message d'erreur
    //* Paramètres : aucun
    //*
    //* Valeur de retour : const std::string&, le message (vide si aucune erreur).
    //---------------------------------------------------------------------------------------------
    const std::string& lastError() const { return m_lastError; }

    // ---- Connexion a l'interface USB -----------------------------------

    //---------------------------------------------------------------------------------------------
    //* Fonction open : initialise la DLL et ouvre l'interface USB
    //* Paramètres : aucun
    //*
    //* Valeur de retour : bool, true si l'interface est connectée, false sinon.
    //---------------------------------------------------------------------------------------------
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

    //---------------------------------------------------------------------------------------------
    //* Fonction close : ferme l'interface USB
    //* Paramètres : aucun
    //*
    //* Valeur de retour : aucune (void).
    //---------------------------------------------------------------------------------------------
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

    //---------------------------------------------------------------------------------------------
    //* Fonction setChannel : modifie la valeur d'un canal dans la trame
    //* Paramètres :
    //*  - int channel : numéro du canal (1 à 511)
    //*  - unsigned char value : valeur du canal (0 à 255)
    //*
    //* Valeur de retour : bool, true si le canal est valide, false sinon.
    //---------------------------------------------------------------------------------------------
    bool setChannel(int channel, unsigned char value)
    {
        if (channel < 1 || channel >= BLOCK_SIZE) return false;
        std::lock_guard<std::mutex> lock(m_mutex);
        m_block[channel - 1] = value;
        return true;
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction channel : lit la valeur d'un canal dans la trame
    //* Paramètres :
    //*  - int channel : numéro du canal (1 à 511)
    //*
    //* Valeur de retour : unsigned char, la valeur du canal, 0 si le canal est invalide.
    //---------------------------------------------------------------------------------------------
    unsigned char channel(int channel) const
    {
        if (channel < 1 || channel >= BLOCK_SIZE) return 0;
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_block[channel - 1];
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction setChannels : écrit plusieurs canaux consécutifs dans la trame
    //* Paramètres :
    //*  - int firstChannel : premier canal à écrire
    //*  - const unsigned char* values : tableau des valeurs
    //*  - int count : nombre de canaux à écrire
    //*
    //* Valeur de retour : bool, true si l'écriture est faite, false si un paramètre est invalide.
    //---------------------------------------------------------------------------------------------
    bool setChannels(int firstChannel, const unsigned char* values, int count)
    {
        if (!values || firstChannel < 1 || count < 0 || firstChannel + count > BLOCK_SIZE)
            return false;
        std::lock_guard<std::mutex> lock(m_mutex);
        std::memcpy(m_block + firstChannel - 1, values, count);
        return true;
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction clear : met tous les canaux à 0 sans envoyer la trame
    //* Paramètres : aucun
    //*
    //* Valeur de retour : aucune (void).
    //---------------------------------------------------------------------------------------------
    void clear()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        std::memset(m_block, 0, sizeof(m_block));
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction send : envoie la trame courante à l'interface
    //* Paramètres : aucun
    //*
    //* Valeur de retour : bool, true si l'envoi réussit, false sinon.
    //---------------------------------------------------------------------------------------------
    bool send()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_cmd || !m_open) return false;
        return m_cmd(DHC_DMXOUT, BLOCK_SIZE, m_block) > 0;
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction blackout : met tous les canaux à 0 et envoie la trame
    //* Paramètres : aucun
    //*
    //* Valeur de retour : bool, true si l'envoi réussit, false sinon.
    //---------------------------------------------------------------------------------------------
    bool blackout()
    {
        clear();
        return send();
    }

    //---------------------------------------------------------------------------------------------
    //* Fonction command : envoie directement une commande DHC_* à la DLL
    //* Paramètres :
    //*  - int cmd : code de la commande
    //*  - int param : paramètre de la commande
    //*  - unsigned char* data : données de la commande
    //*
    //* Valeur de retour : int, la réponse de la DLL, DHE_ERROR_NOTOPEN si elle n'est pas chargée.
    //---------------------------------------------------------------------------------------------
    int command(int cmd, int param, unsigned char* data)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_cmd ? m_cmd(cmd, param, data) : DHE_ERROR_NOTOPEN;
    }

private:
    //---------------------------------------------------------------------------------------------
    //* Fonction unload : ferme l'interface et décharge la DLL
    //* Paramètres : aucun
    //*
    //* Valeur de retour : aucune (void).
    //---------------------------------------------------------------------------------------------
    void unload()
    {
        close();
        if (m_dll) {
            ::FreeLibrary(m_dll);
            m_dll = nullptr;
        }
        m_cmd = nullptr;
    }

    HMODULE         m_dll = nullptr;
    bool            m_open = false;
    int             m_version = 0;
    std::string     m_lastError;

    mutable std::mutex m_mutex;
};

#endif // DASHARDDMX_H