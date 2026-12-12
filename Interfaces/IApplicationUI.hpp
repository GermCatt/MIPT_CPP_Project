//
// Created by Леонид Наумов on 12.12.2026.
//

#ifndef MIPT_CPP_PROJECT1_IAPPLICATIONUI_HPP
#define MIPT_CPP_PROJECT1_IAPPLICATIONUI_HPP

class IApplicationUI {
public:
  virtual void Run() = 0;
  virtual ~IApplicationUI() = default;
};

#endif // MIPT_CPP_PROJECT1_IAPPLICATIONUI_HPP
