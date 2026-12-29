# Aurora: a library project of the original build. The files are listed in the order of their objects in the executable.
jade_library(aurora "..\\commoninclude" "/G7"
  aurtexman.cpp
  aurmodel.cpp
  aurmodelparse.cpp
  aurdxcore.cpp
  aurora.cpp
  cdgeometry.cpp
  aurmatlib.cpp
  aurlite.cpp
  aurstringfont.cpp
  aurgui.cpp
  aurbehavior.cpp
  aurcamera.cpp
  partcollision.cpp
  aurfont.cpp
  aurscene.cpp
  aurwindmanager.cpp
  aurmaterial.cpp
  aurmodelrender.cpp
  aurinternal.cpp
  ltifontscale.cpp
  auranim.cpp
  aurgrass.cpp
  aurconsole.cpp
  aurscenemanager.cpp
  aurtrigger.cpp
  vertconv.cpp
  aurimage.cpp
  aurtexcontrol.cpp
  aurglext.cpp
  aurpostprocess.cpp
  aurio.cpp
  aurskin.cpp
  aurshadowmanager.cpp
  auremitter.cpp
  aurdxpool.cpp
  aurvertexprog.cpp
  FCString.cpp
  fontcache.cpp
  xfontmanager.cpp
  wordwrap.cpp
  aurstring.cpp
  aurlightmanager.cpp
  aurrenderinterfacecore.cpp
  aurtristripper.cpp)

# aurora.lib also holds the objects of AuroraInterface and Math3D (inferred): in the executable they stand between
# the objects of Aurora, where only the search of one common library puts them.
# Both projects have an aurmodel.obj. A library holds one object of a name, so the one of Aurora took the place of the
# other, and the executable gets CAuroraModel from aurorainterface.lib, behind all of aurora.lib (inferred).
target_sources(aurora PRIVATE $<FILTER:$<TARGET_OBJECTS:aurorainterface>,EXCLUDE,/aurmodel\\.cpp> $<TARGET_OBJECTS:math3d>)
