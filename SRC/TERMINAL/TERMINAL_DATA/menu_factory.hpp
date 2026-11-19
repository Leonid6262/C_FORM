#pragma once
#include "settings_eep.hpp"
#include "version.hpp"

namespace menu_alias {
  using vt   = EVarType;
  using o    = CMenuNavigation::MenuNode;
  using nm   = CMenuNavigation::ENodeMode;
}

// таблица переводов (масштабируемая)
static const struct {
    const char* SETTINGS[G_CONST::Nlang]       = {"УСТАВКИ",         "SETPOINT",         "УСТАВКИ"          };
    const char* BRIDGE[G_CONST::Nlang]         = {"МОСТ",            "BRIDGE",           "МIСТ"             };
    const char* TESTS[G_CONST::Nlang]          = {"ТЕСТЫ",           "TESTS",            "ТЕСТИ"            };
    const char* TESTS_S[G_CONST::Nlang]        = {"СТАНДАРТ",        "STANDARD",         "СТАНДАРТ"         };
    const char* TESTS_M[G_CONST::Nlang]        = {"РУЧНОЙ РЕЖИМ",    "MANUAL MODE",      "РУЧНИЙ РЕЖИМ"     };
    const char* INFO[G_CONST::Nlang]           = {"ИНФОРМАЦИЯ",      "INFO",             "IНФОРМАЦIЯ"       };
    const char* LANGUAGE[G_CONST::Nlang]       = {"ЯЗЫК",            "LANGUAGE",         "МОВА"             };  
} Mn;


//--- Фабрика дерева меню ---
/*
  Структура узла:

  { "Name", {children}, &var, un, cd, p, vt, nm, min, max }

  un - размерност
  cd - коэффициент отображения
  p  - точность
  vt - тип переменной
  nm - тип узла
*/
inline std::vector<menu_alias::o> MENU_Factory(CEEPSettings& rSet, CC_PULSES& rCP) {
                                                   
  auto& set = rSet.getSettings();
  
  using namespace menu_alias;
  
  unsigned short l = set.Language - 1;                          // Установка языка отображения согласно уставке
  
  enum Precision : unsigned char { p0, p1, p2, p3, p4 };        // количество знаков после запятой p4->0.0001
 
  std::vector<o> MENU = {
  o(Mn.TESTS[l],{
    o(Mn.BRIDGE[l],{
      o("1UF 2UB 3VF 4VB",{}, rCP.getPointerSelNbridge(), "", 1, p0, vt::ushort, nm::Ed1V, 1, 4),}),
    o(Mn.TESTS_S[l],{
      o("10-10-6deg", {}, rCP.getPointerTestC1(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
      o("10-70-60deg",{}, rCP.getPointerTestC2(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
      o("25-25-6deg", {}, rCP.getPointerTestC3(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
      o("25-75-6deg", {}, rCP.getPointerTestC4(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),}),
    o(Mn.TESTS_M[l],{}),
  }),
  o(Mn.INFO[l],{
      o("Description:", {}, static_cast<void*>(const_cast<char*>(BuildInfo::Description)), "", 1, p0,vt::text, nm::In1V),      
      o("Commit Date:", {}, static_cast<void*>(const_cast<char*>(BuildInfo::CommitDate)),  "", 1, p0,vt::text, nm::In1V),
      o("Build Date:",  {}, static_cast<void*>(const_cast<char*>(BuildInfo::BuildDate)),   "", 1, p0,vt::text, nm::In1V),
  }),
  o(Mn.SETTINGS[l],{        
      o("Language:", {}, &set.Language,"", 1, p0, vt::ushort, nm::Ed1V, 1, G_CONST::Nlang),})
  };
  
  return MENU;
}
