# The game tree. Each folder is one project of the original build; CommonInclude holds the headers they share.
# A project is built as soon as it holds a source file.
foreach(project Warriors script Aurora exobase AuroraInterface Math3D exoinput exosound exomovieplayer namegen minigame)
  add_subdirectory(${project})
endforeach()

jade_program(JadeEmpire Warriors Warriors.rc
  script aurora exobase aurorainterface math3d exoinput exosound soundapi exomovieplayer namegen minigame)
