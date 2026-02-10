# 查找当前�?��下的所有源文件
# 并将名称保存�? DIR_ePaper_SRCS 变量
aux_source_directory(. DIR_LCD_SRCS)

include_directories(../Config)

# 生成链接�?
add_library(LCD ${DIR_LCD_SRCS})
target_link_libraries(LCD PUBLIC Config)