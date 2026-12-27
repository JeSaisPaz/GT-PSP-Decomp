// gtts:camera inside the game's script VM. The race's cameras are C++ (runtime/mod/api/host_camera.cpp,
// race_camera.cpp); the page where a dealer shows a car has a scene that takes its commands from here.

type Any = any;

function told(name: string, args: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")(name, args));
}

let watched: boolean = false;

// The scene with the car a dealer shows, nil when there is none. A name that is not there ends the game, and the
// dealers' page has this one.
function carScene(): Any {
  if (__var("gtts:launch::openMenu")() != "DealerRoot") {
    return null;
  }
  const page: Any = __var("__projects__::ArcadeProject::BuyCarRoot");
  if (page.popup == null || page.car_loaded != true || page.closing != false) {
    return null;
  }
  return __var("__projects__::ArcadeProject::BuyCarRoot::SceneFace");
}

// Every frame once a mod has moved that scene's camera.
function follow(deltaMs: float): void {
  const scene: Any = carScene();
  const lines: Any = __var("gtts:events::host")("camera.menu", [scene != null] as Any);
  if (scene == null || lines == null) {
    return;
  }
  let i: int = 0;
  while (i < 4) {
    scene.execCommand(lines[i]);
    i = i + 1;
  }
}

export function setView(view: Any, car: Any): Any {
  return told("camera.view", [view, car, __var("gtts:events::racing")()]);
}

export function setCamera(shot: Any): Any {
  const menu: boolean = carScene() != null;
  if (menu && !watched) {
    watched = true;
    __var("gtts:events::onFrame")(follow as Any);
  }
  return told("camera.shot", [shot, menu, __var("gtts:events::racing")()]);
}

export function resetCamera(): Any {
  return told("camera.reset", []);
}
