#include "str_utils.hpp"

#define DIMENSION_ERROR "The panel dimensions do not match."

void StrUtils::ConcatPanels(std::vector<std::string>& left_panel, std::vector<std::string>& right_panel, int count_lines){
    FillPanels(left_panel, count_lines);
    FillPanels(right_panel, count_lines);
    if (left_panel.size() != right_panel.size()) throw std::invalid_argument(DIMENSION_ERROR);
    for (int i = 0; i < count_lines; i++){
        right_panel[i].append(max_panel_size_-right_panel[i].size(), ' ');
        left_panel[i].append(indent_);
        left_panel[i].append(right_panel[i]);
    }
}

void StrUtils::FillPanels(std::vector<std::string>& panel, int size){
    while (panel.size() < size){
        panel.push_back(std::string(max_panel_size_, ' '));
    }
}

std::vector<std::string> StrUtils::StringToPanel(std::string str){
    std::vector<std::string> result;
    char* sym_ptr = str.data();
    std::string tmp_str;
    int sym_counter = 0;
    while (*sym_ptr){
        if (*sym_ptr == '\n') {
            sym_counter = 0;
            result.push_back(tmp_str);
            tmp_str = "";
            sym_ptr++;
            continue;
        }
        tmp_str.append(sym_ptr++, 1);
        if (!(++sym_counter % max_panel_size_)) {
            result.push_back(tmp_str);
            tmp_str = "";
        }
    }
    if (tmp_str != "") result.push_back(tmp_str);
    return result;
}