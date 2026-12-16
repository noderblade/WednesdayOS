/* Scalable, deliberately low-colour artwork on a 48-unit grid. */
const artDefs =
  '<svg class="svgdefs" xmlns="http://www.w3.org/2000/svg" aria-hidden="true"><defs>' +
  '<linearGradient id="stone" x2="0.82" y2="1"><stop stop-color="#fff"/><stop offset=".44" stop-color="#e0e0d9"/><stop offset=".68" stop-color="#aaaeb3"/><stop offset="1" stop-color="#555368"/></linearGradient>' +
  '<linearGradient id="sand" x2=".28" y2="1"><stop stop-color="#fffdd5"/><stop offset=".64" stop-color="#ffdf53"/><stop offset="1" stop-color="#c38216"/></linearGradient>' +
  '<linearGradient id="sky" x2=".75" y2="1"><stop stop-color="#b9feff"/><stop offset=".4" stop-color="#32c1ff"/><stop offset="1" stop-color="#181a84"/></linearGradient>' +
  '<radialGradient id="ocean" cx=".28" cy=".2" r=".83"><stop stop-color="#9bfafa"/><stop offset=".42" stop-color="#2a93fc"/><stop offset=".78" stop-color="#1931b2"/><stop offset="1" stop-color="#060648"/></radialGradient>' +
  '<linearGradient id="grass" x2=".32" y2="1"><stop stop-color="#f8fb61"/><stop offset=".4" stop-color="#69da36"/><stop offset="1" stop-color="#046929"/></linearGradient>' +
  '<linearGradient id="poly" x2=".18" y2="1"><stop stop-color="#24982d"/><stop offset="1" stop-color="#42da35"/></linearGradient>' +
  '<linearGradient id="disc" x2="1" y2=".84"><stop stop-color="#fef9dd"/><stop offset=".23" stop-color="#71ebe8"/><stop offset=".43" stop-color="#eee"/><stop offset=".58" stop-color="#8586ba"/><stop offset=".84" stop-color="#fcdbea"/><stop offset="1" stop-color="#bcb54a"/></linearGradient>' +
  '<symbol id="polywog" viewBox="0 0 170 140"><path d="M1 97Q9 97 14 84L22 64Q24 59 27 59L35 42 46 31 52 21 68 10Q78 2 94 3L110 4 120 8 136 12Q161 18 164 37L168 50Q170 74 157 82L140 93 136 109 127 125 116 132Q115 139 110 137L110 132Q109 129 104 131L95 135Q89 135 93 130L102 125Q105 122 102 121L94 120Q89 116 94 115L103 115Q107 115 106 108L111 108Q117 102 111 101L92 103Q59 102 37 88 32 86 35 93 38 101 32 99L24 94 21 101Q21 113 16 107L12 94Q1 99 1 97" fill="url(#poly)"/></symbol></defs></svg>';
const frogLogo = '<svg viewBox="0 0 170 140" aria-hidden="true"><use href="#polywog"/></svg>';
const iconArt = {};
const monitor =
  '<path fill="#737281" d="M8 3H39L42 7V32L39 35H9L6 31V6Z"/><path fill="url(#stone)" d="M6 4H37V29H6Z"/><path fill="none" stroke="#fff" d="M7 28V5H36"/><path fill="#181a2d" d="M10 7H33V25H10Z"/><path fill="url(#sky)" d="M12 9H31V23H12Z"/><path fill="#eefaff" stroke-width="1" d="M17 11H28V20H17ZM17 14H28"/><path stroke="#155aba" d="M18 12H27"/><path fill="#9e9c9b" d="M6 30H38L41 33V40H4V33Z"/><path fill="#e1dfce" d="M4 33H38V40H4Z"/><path d="M23 36H35M7 36H11"/><path stroke="#55f637" d="M13 36H15"/><path fill="url(#stone)" d="M6 38H31L38 44V46H1V44Z"/><path stroke-width="2.5" stroke-dasharray="2 1.5" stroke="#605e62" d="M7 40H30M5 43H33"/>';
const paper =
  '<path fill="#fff" d="M8 2H32L41 11V46H8Z"/><path fill="url(#stone)" d="M32 2V11H41"/><path fill="none" stroke="#999" d="M10 44H39V13"/>';
const globe =
  '<circle cx="24" cy="24" r="21" fill="url(#ocean)"/><path stroke="#084b30" stroke-width="1" fill="url(#grass)" d="M4 20L8 13 15 7 22 5 25 7 23 10 16 10 20 13 18 17 13 16 11 20 15 24 14 26 9 23 7 21ZM15 25L21 23 24 26 29 27 28 31 25 34 23 40 20 43 19 39 19 34 15 30ZM29 6L35 8 41 13 43 19 39 23 36 20 31 22 28 19 30 16 34 13 30 12 27 15 24 12ZM34 23L41 24 44 28 40 36 36 36 33 32 30 28Z"/><path stroke="#fff" stroke-width="1.7" fill="none" opacity=".7" d="M7 17Q12 6 22 6"/>';
const drive =
  '<path fill="#6c6771" d="M9 10H38L46 29V38H2V28Z"/><path fill="url(#stone)" d="M9 9H38L46 28H2Z"/><path fill="#dedfd6" d="M2 28H45V37H2Z"/><path stroke="white" d="M4 30H43"/><path d="M8 33H33"/><path stroke="#058524" stroke-width="3" d="M37 33H41"/>';
const noteArt =
  '<path d="M17 9L40 3V29Q39 35 33 36C25 37 23 30 29 27Q32 25 36 26V12L21 16V35C20 43 10 45 7 41Q3 34 17 32Z" fill="url(#sky)"/><path d="M18 10L38 5" stroke="#fff"/>';
iconArt[1] =
  '<path fill="none" stroke-width="4" d="M9 17V25H39V21M24 24V37"/><path fill="none" stroke="#ffe058" stroke-width="2" d="M9 17V25H39V21M24 24V37"/><g transform="translate(-1 0) scale(.5)">' +
  monitor +
  '</g><g transform="translate(24 0) scale(.5)">' +
  monitor +
  '</g><g transform="translate(9 17) scale(.66)">' +
  monitor +
  '</g>';
iconArt[2] =
  '<g transform="translate(0 11) scale(1 .9)">' +
  drive +
  '</g><g transform="translate(3 0) scale(.85)">' +
  globe +
  '</g>';
iconArt[3] =
  '<path fill="#fff" d="M3 2H44V44H3Z"/><path fill="#98c6f4" d="M4 24L13 19 21 23 27 16 37 25 44 22V42H4Z"/><path fill="#18284e" d="M4 40L14 28 18 32 25 24 35 35 39 30 44 38V43H4Z"/><path fill="#fff" stroke="none" d="M12 31L14 28 18 32 14 30ZM20 31L25 25 29 31 24 29Z"/><text x="5" y="18" stroke="none" font-family="Arial,sans-serif" font-weight="900" font-size="16" letter-spacing="-1.7" fill="#121b3b">f<tspan fill="#ed3735">co</tspan></text>';
iconArt[4] =
  globe +
  '<ellipse cx="24" cy="24" rx="11" ry="21" fill="none" stroke="#bce6a0" opacity=".8"/><path fill="none" stroke="#c6efc1" opacity=".8" d="M3 24H45M7 12Q23 19 41 12M7 36Q23 29 41 36"/><path stroke="#175529" fill="url(#grass)" d="M27 29C36 21 49 25 46 34 43 45 28 44 25 38L34 34 23 35Z"/>';
iconArt[5] =
  '<path fill="#616576" d="M3 8L10 3H42L45 7V43L38 46H3Z"/><path fill="url(#stone)" d="M3 8H38V46H3Z"/><path fill="#333440" d="M5 10H36V44H5Z"/><circle fill="url(#stone)" cx="20" cy="31" r="12"/><circle fill="#171721" cx="20" cy="31" r="9"/><circle fill="url(#stone)" cx="20" cy="31" r="5"/><circle fill="#0b1120" cx="13" cy="15" r="4"/><g transform="translate(16 0) scale(.77)">' +
  noteArt +
  '</g>';
iconArt[6] =
  '<path fill="#131379" d="M4 45L15 10Q16 3 26 3H46L42 15H27L26 19H40L36 29H22L17 45Z"/><path fill="url(#sky)" d="M3 42L14 9Q16 2 24 2H45L40 12H25L23 18H38L34 26H20L15 42Z"/><path stroke="#fdfed1" stroke-width="1.7" fill="none" d="M7 36L16 10Q17 5 24 5H40"/><path stroke="#194293" fill="none" d="M4 35Q-5 31 12 19M23 13Q40 6 45 13T25 31L17 34 24 28"/>';
iconArt[7] =
  '<path stroke="#303b4f" fill="url(#stone)" d="M5 9L11 40Q22 48 36 40L43 9Z"/><path stroke="#879093" fill="none" d="M9 14L14 39M14 15L18 41M19 16L21 42M25 15L25 42M30 14L29 40M36 13L33 40M40 11L35 40M9 22Q22 30 40 22M10 32Q23 40 38 32"/><ellipse fill="#e4e6ed" cx="24" cy="10" rx="19" ry="7"/><ellipse fill="#66677b" cx="24" cy="10" rx="16" ry="4"/><path stroke-width=".8" stroke="#0a4620" fill="#129e52" d="M15 27L20 20 24 20 30 28 26 30 22 24 20 28 23 29 16 30ZM16 31L23 32 21 35 27 35 29 31 32 34 30 38 18 38Z"/>';
iconArt[8] =
  '<path fill="#bd8223" d="M2 8H17L21 13H43V42H2Z"/><path stroke="#fffba6" d="M4 21V10H16L21 15H40"/><path fill="#fff" d="M6 13H36L40 20H6Z"/><path fill="url(#sand)" d="M3 18H19L23 15H46L43 42H3Z"/><path stroke="#fffdb6" d="M5 40V20H20L24 17H44" fill="none"/>';
iconArt[10] = monitor;
iconArt[11] =
  '<g transform="rotate(-14,21,26)"><rect x="5" y="9" width="25" height="32" fill="#f3f5ff"/><rect x="7" y="11" width="21" height="28" fill="#047e9c"/><path stroke="#7cf9f7" fill="none" d="M9 14L25 36M9 36L25 14M17 13V36M9 25H25"/></g><g transform="rotate(22,28,21)"><rect x="16" y="4" width="25" height="35" fill="white"/><path fill="#0d1737" d="M28 14Q16 24 23 25Q26 26 28 23L26 28H31L29 23Q36 28 35 22Z"/><path stroke="#0d1737" d="M18 11L20 7 22 11M36 36L38 32 39 36" fill="none"/></g>';
iconArt[12] =
  paper +
  '<path stroke="#485572" stroke-width="1.8" d="M13 10H26M13 16H36M13 21H33M13 26H36M13 31H24M13 36H35"/>';
iconArt[13] =
  '<path fill="url(#stone)" d="M2 5H45V41H2Z"/><path stroke="navy" stroke-width="5" d="M4 9H43"/><path fill="none" stroke-width="2" d="M7 18H40M7 26H40M7 34H40"/><path fill="url(#sand)" d="M14 14H20V22H14ZM27 22H33V30H27ZM11 30H17V38H11Z"/>';
iconArt[14] = iconArt[18] =
  '<circle cx="24" cy="24" r="21" fill="url(#ocean)"/><text x="14" y="36" font-family="Georgia,serif" stroke="none" font-size="36" font-weight="bold" fill="#fff">' +
  '?' +
  '</text>';
iconArt[15] =
  '<circle cx="24" cy="24" r="21" fill="url(#stone)"/><circle cx="24" cy="24" r="17" fill="#fff"/><path stroke-width="3" stroke="#080f2b" fill="none" d="M24 10V24L34 29"/><path stroke="red" d="M13 34L24 24"/>';
iconArt[16] =
  '<path fill="url(#sand)" d="M4 18C7 3 43 -5 45 18Q44 26 33 24C26 22 24 27 28 32C39 52 -1 46 4 18Z"/><circle fill="red" cx="14" cy="16" r="5"/><circle fill="#1682f2" cx="27" cy="11" r="5"/><circle fill="green" cx="12" cy="28" r="5"/><path fill="#874020" d="M43 4L29 31Q25 37 22 34L39 3Z"/><path fill="url(#sky)" d="M24 29Q15 29 15 43L27 36Z"/>';
iconArt[17] =
  '<g transform="scale(.94)">' +
  monitor +
  '</g><rect x="23" y="21" width="24" height="24" fill="#e63319"/><path stroke="white" stroke-width="4" d="M28 26L42 40M28 40L42 26"/>';
iconArt[19] =
  '<path fill="url(#sand)" d="M3 18H10L24 7V41L10 30H3Z"/><path stroke="#14233b" fill="none" stroke-width="3.2" d="M28 17Q35 24 28 31M33 11Q46 24 33 37M38 5Q54 24 38 43"/>';
iconArt[20] =
  '<path fill="url(#grass)" stroke="#084d16" stroke-width="2.3" d="M10 4L43 24 10 44Z"/><path stroke="#dcffa1" fill="none" d="M13 36V9L34 22"/>';
iconArt[21] = monitor + '<path fill="#fff" d="M27 27V45L33 39 44 37Z"/>';
iconArt[22] =
  iconArt[19].split('<path stroke="#142')[0] +
  '<path stroke="#a60000" stroke-width="5" d="M28 15L44 32M28 32L44 15"/>';
iconArt[23] = drive;
iconArt[24] =
  '<circle cx="24" cy="24" r="21" fill="url(#disc)"/><circle cx="24" cy="24" r="6" fill="white"/>';
const arrowMark =
  '<path fill="white" d="M1 33H15V47H1Z"/><path stroke="#00106c" fill="#00106c" d="M4 43Q3 36 8 37V35L13 39 8 42V40Q6 39 4 43Z"/>';
function graphic(i, shortcut = false) {
  i = Number(i);
  if (i === 9) return '<span class="froggy"></span>';
  return (
    '<svg viewBox="0 0 48 48" stroke="#121329" stroke-width="1.55" stroke-linejoin="round" aria-hidden="true">' +
    (iconArt[i] || iconArt[8]) +
    (shortcut ? arrowMark : '') +
    '</svg>'
  );
}
function decorate(parent) {
  for (const n of parent.querySelectorAll('[data-icon]')) n.innerHTML = graphic(n.dataset.icon);
  for (const n of parent.querySelectorAll('.logo')) n.innerHTML = frogLogo;
}
