{'base': [],
 'top': [('    searchMe = this;\n', ''), ('    SwampString lowerName = BeepLib::MakeLower(name);\n', '    searchMe = this;\n    SwampString lowerName = BeepLib::MakeLower(name);\n')],
 'addr': [('static const HottieBundle* searchMe;', 'static const HottieBundle* searchMe;\nconst HottieBundle** SearchMeAddr() { return &searchMe; }\n')],
 'addr_top': [('static const HottieBundle* searchMe;', 'static const HottieBundle* searchMe;\nconst HottieBundle** SearchMeAddr() { return &searchMe; }\n'), ('    searchMe = this;\n', ''), ('    SwampString lowerName = BeepLib::MakeLower(name);\n', '    searchMe = this;\n    SwampString lowerName = BeepLib::MakeLower(name);\n')],
 'late': [('    searchMe = this;\n', ''), ('    const HottieFile* p = std::lower_bound(', '    searchMe = this;\n    const HottieFile* p = std::lower_bound(')],
 'addr_late': [('static const HottieBundle* searchMe;', 'static const HottieBundle* searchMe;\nconst HottieBundle** SearchMeAddr() { return &searchMe; }\n'), ('    searchMe = this;\n', ''), ('    const HottieFile* p = std::lower_bound(', '    searchMe = this;\n    const HottieFile* p = std::lower_bound(')]}
