-- [[
--  Moon Build System (MBS) "build.lua" File
--  source of MBS is: https://gitlab.com/Oglo12/mbs
-- ]]

local tobi = mbs.create_executable("tobi")

tobi:add_include_directory("include")

tobi:add_source_file("src/main.c", "main_obj")
tobi:add_source_file("src/string_utils.c", "string_utils_obj")
