#ifndef STR_UTILS_HPP
#define STR_UTILS_HPP

#include <vector>
#include <stdexcept>
#include <string>

class StrUtils{
private:
    const int max_panel_size_ = 40;
    const std::string indent_ = "  ▐  ";
public:
    std::vector<std::string> StringToPanel(std::string str);
    void ConcatPanels(std::vector<std::string>& left_panel, std::vector<std::string>& right_panel, int count_lines);
    void FillPanels(std::vector<std::string>& panel, int size);
};

#endif