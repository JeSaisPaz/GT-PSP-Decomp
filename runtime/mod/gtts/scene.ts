// gtts:scene inside the game's script VM: light and fog of a race. The work is C++ (runtime/mod/api/host_scene.cpp,
// race_scene.cpp).

type Any = any;

function told(name: string, args: Any): Any {
  return __var("gtts:events::answer")(__var("gtts:events::host")(name, args));
}

export function setScene(change: Any): Any {
  return told("scene.set", [change, __var("gtts:events::racing")()]);
}

export function resetScene(): Any {
  return told("scene.reset", []);
}
