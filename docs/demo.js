// 浏览器模拟：不连接真实机器人。
const robot = document.querySelector("#robot"),
  arena = document.querySelector(".arena"),
  statusText = document.querySelector("#status");
let x = 0,
  y = 0,
  command = "stop",
  last = 0;
const names = {
  forward: "Moving forward",
  backward: "Moving backward",
  left: "Turning left",
  right: "Turning right",
  stop: "Stopped",
};
function setCommand(next) {
  command = next;
  statusText.textContent = names[next];
  document
    .querySelectorAll("[data-command]")
    .forEach((b) =>
      b.classList.toggle(
        "active",
        b.dataset.command === next && next !== "stop",
      ),
    );
}
document.querySelectorAll("[data-command]").forEach((button) => {
  button.addEventListener("pointerdown", (event) => {
    event.preventDefault();
    button.setPointerCapture(event.pointerId);
    setCommand(button.dataset.command);
  });
  button.addEventListener("pointerup", () => setCommand("stop"));
  button.addEventListener("pointercancel", () => setCommand("stop"));
  button.addEventListener("click", (event) => {
    if (event.detail === 0) {
      setCommand(button.dataset.command);
      setTimeout(() => setCommand("stop"), 180);
    }
  });
});
const keys = {
  w: "forward",
  s: "backward",
  a: "left",
  d: "right",
  " ": "stop",
};
window.addEventListener("keydown", (event) => {
  if (
    keys[event.key.toLowerCase()] &&
    !event.target.matches("button,a,input,textarea")
  ) {
    event.preventDefault();
    setCommand(keys[event.key.toLowerCase()]);
  }
});
window.addEventListener("keyup", (event) => {
  if (keys[event.key.toLowerCase()]) setCommand("stop");
});
window.addEventListener("blur", () => setCommand("stop"));
document.addEventListener("visibilitychange", () => {
  if (document.hidden) setCommand("stop");
});
function frame(time) {
  const delta = Math.min((time - last) / 1000, 0.04);
  last = time;
  const speed = 100 * delta;
  if (command === "forward") y -= speed;
  if (command === "backward") y += speed;
  if (command === "left") x -= speed;
  if (command === "right") x += speed;
  const maxX = Math.max(0, arena.clientWidth / 2 - 35),
    maxY = Math.max(0, arena.clientHeight / 2 - 45);
  x = Math.max(-maxX, Math.min(maxX, x));
  y = Math.max(-maxY, Math.min(maxY, y));
  robot.style.left = `calc(50% + ${x}px)`;
  robot.style.top = `calc(50% + ${y}px)`;
  requestAnimationFrame(frame);
}
requestAnimationFrame(frame);
