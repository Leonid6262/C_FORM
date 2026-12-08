#pragma once

namespace menu_alias {
  using vt   = EVarType;
  using o    = CMenuNavigation::MenuNode;
  using nm   = CMenuNavigation::ENodeMode;
}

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

inline std::vector<menu_alias::o> MENU_Factory(CC_PULSES& rCP) {
                                                   
  using namespace menu_alias; 
  enum Precision : unsigned char { p0, p1, p2, p3, p4 };        // количество знаков после запятой p4->0.0001
 
  std::vector<o> MENU = {
  o("МОСТ",{
    o("FU BU FV BV FU+f",{}, rCP.getPointerSelNbridge(), "", 1, p0, vt::ushort, nm::Ed1V, 1, 5),}),
  o("ИМПУЛЬСЫ",{
    o("10-10-06deg", {}, rCP.getPointerTestC1(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
    o("25-25-06deg", {}, rCP.getPointerTestC3(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
    o("10-70-60deg", {}, rCP.getPointerTestC2(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
    o("25-75-60deg", {}, rCP.getPointerTestC4(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),
    o("25-50-1kHz",  {}, rCP.getPointerTestC5(), "", 1, p0, vt::vbool, nm::Ed1V, 0, 1),}),
  };
  return MENU;
}
