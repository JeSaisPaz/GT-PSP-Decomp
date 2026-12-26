// The start page of a --car-portrait run (car_portrait_page.cpp): one car on the game's own car stage, no menus.
// Own code; replaces the game's boot script for that run. "@load" and "@paint" are filled in at launch.
// Build: node tools/gtts/gtts.mjs build runtime/app/portrait/page.ts -o page.adc, then the bytes into page.inc:
//   od -An -v -tu1 -w24 page.adc | sed 's/  */,/g; s/^,//; s/$/,/' > runtime/app/portrait/page.inc
__exactLayout();
let BootRoot!: AdhocVal;
let SceneFace!: AdhocVal;
let context!: AdhocVal;
let onInitialize!: AdhocVal;
let onLoad!: AdhocVal;
let reflections!: AdhocVal;
let render_context!: AdhocVal;
let showCar!: AdhocVal;
let update_context!: AdhocVal;
__sourceFile("page.ts");
__module(["BootProject"]);
__import(["main", "main"], "SequenceUtil", "nil");
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("onLoad", (update_context: AdhocVal) => {
  let render_context!: AdhocVal;
  update_context.createRenderContext((1 as int));
  render_context = update_context.getRenderContext((0 as int));
  __var("SequenceUtil::startPage", 1)(render_context, BootRoot);
  return;
});
__leave(1, 1);
__state(0);
__module(["BootProject"]);
__module(["BootRoot"]);
__pushStmt((null as unknown as AdhocVal));
__rawMethodDefine("onInitialize", (context: AdhocVal) => {
  context.pushEvent(__var("main::menu::MFunctionEvent", 0)(showCar, context));
  return (2 as int);
});
__pushStmt((null as unknown as AdhocVal));
__rawFunctionDefine("showCar", (context: AdhocVal) => {
  let reflections!: AdhocVal;
  // The stage takes commands only once it has been drawn.
  context.sync((0.2 as float));
  SceneFace.visible = true;
  SceneFace.setClearColorBuffer(false);
  SceneFace.execCommand("setCameraPosition -2.0 1.25 -6.2");
  SceneFace.execCommand("setCameraLookAt 0.0 0.55 0.0");
  SceneFace.execCommand("setCameraFovY 26");
  SceneFace.execCommand("setCameraUp 0.0 1.0 0.0");
  SceneFace.execCommand("setLightDir -0.3 0.5 -0.2");
  SceneFace.execCommand("setLightDiffuse 0.7 0.7 0.7");
  SceneFace.execCommand("setLightSpecular 0.9 0.9 0.9");
  SceneFace.execCommand("setGlobalAmbient 0.7 0.7 0.7");
  SceneFace.execCommand("setEnvironmentParameter worldcarlight.AmbientRGBA 0 0 0 1");
  SceneFace.execCommand("@load");
  SceneFace.execCommand("@paint");
  SceneFace.execCommand("setCarOcclusionShadowAlphaScale 2 car");
  SceneFace.execCommand("setModelTranslation 0.0 0.0 0.0 car");
  // What the dealership's paint reflects.
  reflections = __var("main::pdiext::LoadTextureSetFromMemory", 1)(__var("main::pdistd::ReadFile", 2)("piece_gt5m/env/env2.txs")[(("buffer") as unknown as string)]);
  SceneFace.setExternalEnvTextureSet(reflections[(("memory") as unknown as string)]);
  return;
});
__leave(2, 1);
__state(0);
__state(0);
__state(0);
export {};
