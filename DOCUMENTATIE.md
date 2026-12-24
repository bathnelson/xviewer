# XViewer — Technische Documentatie

## Overzicht

`excel-viewer.html` is een **standalone, client-side** webapplicatie (single HTML-bestand) die Excel- en CSV-bestanden inleest, omzet naar JSON, en een interactieve data-verkenner biedt met facetfilters, zoeken, sorteren, groepering en export. Bestanden worden nergens geüpload. Alleen bij een BAG- of WFS-koppeling gaan de gekozen ID's of adressen naar die server, en de kaart haalt achtergrondtegels op.

De viewer zelf is **neutraal**: hij herkent alleen algemene vormen (getal, datum, e-mail, URL, komma-lijsten). Alle kennis over specifieke velden staat in een **manifest**.

## Manifest

Een manifest is JSON in een bestand met extensie `.inc` (ook `.dat` en `.json` worden gelezen; `.json` wordt soms door beveiliging tegengehouden). Manifesten staan bewust niet in deze openbare repository; laad ze vanaf je eigen computer.

- **Laden**: menu Manifest, of het bestand op het startscherm slepen. De browser onthoudt het laatst geladen manifest, inclusief API-sleutels (localStorage). Een manifest dat uit een versleutelde viewer komt, wordt niet onthouden.
- **Bewerken**: Manifest > Manifest bewerken, zie *Manifest-editor*. Fouten in regexps worden gemeld en het oude manifest blijft dan actief.
- **Genereren**: Manifest > Opslaan uit huidige instellingen. Dat is het actieve manifest plus `velden`, `weergave` en `koppelingen`.
- **Opslaan**: als `.inc`, op een plek die je zelf kiest (zie *Bestanden opslaan*).
- **Inbouwen**: Manifest > Viewer met dit manifest opslaan geeft een lege viewer met het manifest erin (`#embeddedManifest`).

Regexps zijn tekst en niet hoofdlettergevoelig. Een lijst betekent "een van deze"; `{"patroon": "ID$", "hoofdletters": true}` is wel hoofdlettergevoelig.

| Onderdeel | Inhoud |
|-----------|--------|
| `kenmerken` | Betekenis van velden, zie hieronder |
| `categorieen` | Groepen in configuratie en filterpaneel: `sleutel`, `label`, `kolomnaam`, `ingeklapt`, `verborgen` |
| `adres` | Regexps voor `straat`, `huisnummer`, `toevoeging`, `postcode`, `plaats`; samengevoegd tot `naam`. Passen er meer kolommen bij `toevoeging` (huisletter en toevoeging), dan komen ze allemaal mee: 12A, 12 RD, 12A ZW, 12-2 |
| `kolommen` | `verbergen`, `nietVerbergen`, `zoekveld`, `welFilter`, `geenFilter`, `groeperenOp`, `titel`, `knopTekst` |
| `hierarchieen` | Gekoppelde filters, bv. stadsdeel > wijk > buurt |
| `sleutels` | Kolomnamen die een koppelsleutel kunnen zijn |
| `kaart` | `achtergrond`, `kleurOp` (kenmerk of kolom), en regexps `lat`, `lon`, `rdX`, `rdY` |
| `bronnen` | WFS- en BAG-bronnen, zie hieronder |
| `velden` | Instellingen per exacte kolomnaam; wint van de regexps |
| `databestanden` | Hoe tabellen uit JavaScript- of JSON-bestanden gelezen worden, zie *JavaScript en JSON* |
| `berekend` | Berekende kolommen: `naam`, `formule`, en zo nodig `decimalen`, `kenmerk`, `omschrijving` |
| `koppelingen` | Koppelingen die opnieuw uit te voeren zijn, zie *Koppelen en kaart* |
| `weergaven` | Benoemde weergaven: filters, zoektekst, sortering, en eventueel zichtbare kolommen en groepering |
| `weergave` | Door de viewer geschreven: kleurprofiel, vaste kolommen, volgorde van filters, kaart |

**Kenmerk**: een kolom krijgt het eerste kenmerk waarvan `kolomnaam` past, of waarvan minstens `minAandeel` van de waarden aan `waarde` voldoet (en minstens één aan `waardeVereist`), tenzij `nietKolomnaam` past. `type` beperkt tot `tekst`, `getal` of `datum`. Verder: `klassen` (met `facet: "klassen"`), `splitsen`, `getalAanvullen` (voorloopnullen), `categorie`, `sleutel`, `zichtbaar`, `filter`, `doorzoekbaar`, `volgorde: "badges"`, `groepswaarde: "gemiddelde"`. `weergave.soort` is `badge` (kleuren per `waarde` of `patroon`), `klasse` (kleuren per klasse: `achtergrond` en `tekstkleur` in `klassen`; `"getal": false` laat het getal achter het label weg), `link` (`url` met `{waarde}`), `valuta` of `eenheid`. Op het configuratiescherm is het kenmerk per kolom te wijzigen.

**Bron**: `naam`, `soort` (`wfs` of `bag`), `url`, `laag`, `sleutel`, `omschrijving`, en zo nodig `apiSleutel`, `apiSleutelNaam`, `apiSleutelIn` (`query` of `header`). Met `"bronnenBeperken": true` vraagt de viewer alleen servers op die in `bronnen` of `toegestaneHosts` staan, ook voor kaarttegels. Dit is een afspraak, geen beveiliging: wie het manifest kan wijzigen, kan ook de lijst wijzigen.

Wat je in de viewer aan `berekend`, `koppelingen` en `weergaven` toevoegt, komt meteen in het actieve manifest en wordt in de browser onthouden. Een weergave bevat de gekozen filterwaarden; let daarop als je het manifest deelt. Zonder actief manifest, of in een opgeslagen viewer, blijft het in de sessie tot je het manifest of de HTML opslaat.

### Manifest-editor

Formulieren voor kenmerken, kolomregels, bronnen en databestanden, plus een tabblad JSON. Alle tabbladen werken op dezelfde kopie (`ed.m`); onderdelen zonder formulier blijven onaangeroerd.

- Regexps verschijnen als regels ("bevat", "is precies", "begint met", ...) als ze zo te lezen zijn (`patroonNaarRegels`), anders als "past op regexp". Een patroon wordt pas herschreven als je de regel aanpast.
- Met een geopende lijst toont de editor welke kolommen passen, en kan hij labels maken van de waarden in die kolommen.
- Bij Databestanden leest "Uit een bestand lezen" de variabelen en veldnamen in. Voorbeeldwaarden komen niet in het manifest.
- Toepassen behoudt de keuzes per kolom (`pasManifestToeMetBehoud`): een kolom verandert alleen mee waar de standaardinstelling verandert en je die nog had. Wijzig je `velden` of `weergave` in de JSON, dan gelden die en worden alle kolommen opnieuw ingesteld.

De kleur van een label of klasse kies je uit een vast palet (`PALET`: twaalf kleuren in vier sterktes, plus de energielabelkleuren). De tekstkleur volgt vanzelf. Een kleur in het manifest die niet in het palet staat, blijft werken en heet in de editor "eigen kleur"; met één knop zet je die per kenmerk om naar de kleur die er het meest op lijkt. Andere kleuren kunnen nog via het tabblad JSON.

### JavaScript en JSON

Bestanden met `const NAAM = [...]` of `const NAAM = {"sleutel": {...}}` (`.js`, `.inc`, `.dat`, `.txt`) en gewone JSON zijn te openen en te koppelen. De code wordt niet uitgevoerd: `leesJsWaarden` leest alleen letterlijke waarden en slaat functies en berekeningen over. Staan er meer tabellen in een bestand, dan kies je er een.

Een object met een sleutel per rij krijgt die sleutel als eerste kolom. Een genest object of een lijst van objecten wordt een kolom per onderdeel (`blok corporatie`); bij meer objecten staan de waarden achter elkaar. Sleutels die met `_` beginnen, tellen niet als rij.

Onder `databestanden` staat per variabelenaam: `naam`, `sleutel` (kolomnaam voor de sleutel), `waarde` (kolomnaam als er per sleutel een losse waarde staat), `velden` (nieuwe namen voor afgekorte velden, of een lijst namen bij rijen als `[3, 1, 0]`) en `codes` (de variabele met teksten bij nummers, voor alle velden of per veld).

### Formules

Eigen rekentaal zonder `eval` (`compileFormule`), in de stijl van Nederlandstalig Excel. Argumenten scheiden met `;`, decimalen met een komma of punt.

- `[Kolomnaam]` (hoofdletters tellen niet mee) of `{kenmerk}`: de eerste kolom met dat kenmerk, zodat de formule ook werkt als de kolom anders heet
- `+ - * / ^`, `&` (tekst plakken), `= <> < <= > >=`
- `ALS`, `SCHAKELEN`, `EN`, `OF`, `NIET`, `ISLEEG`, `EERSTE` (eerste gevulde waarde), `SOM`, `GEMIDDELDE`, `MIN`, `MAX`, `ABS`, `AFRONDEN`, `GETAL`, `JAAR`, `VANDAAG`, `TEKST.SAMENVOEGEN`, `LINKS`, `RECHTS`, `LENGTE`, `HOOFDLETTERS`, `BEVAT`, `PAST` (regexp)

Voorbeelden: `[WOZ waarde] / [BAG oppervlakte]` en `ALS(PAST({energielabel}; "^[E-G]$"); "hoog"; "laag")`. Rekenen met een leeg veld of delen door nul geeft een lege uitkomst; `SOM` en `GEMIDDELDE` slaan lege velden over. Een formule mag eerdere berekende kolommen gebruiken. Ontbreekt een kolom, of heeft het bestand zelf al een kolom met die naam, dan wordt de formule overgeslagen en staat de reden in het venster.

## Koppelen en kaart

- **Bestand koppelen**: kies een of meer sleutelparen (kolom in de lijst = kolom in het bestand) en daarna: join in de lijst, relatie, of rijen toevoegen. Hoofdletters, spaties en voorloopnullen tellen niet mee. Een join neemt bij meer matches de eerste. Met Alles en Niets vink je alle mee te nemen kolommen in één keer aan of uit.
- **Bijwerken** (`maakJoinPlan`, `voerJoinPlanUit`): een kolom die al in de lijst staat, wordt standaard bijgewerkt in plaats van verdubbeld. Lege velden worden aangevuld; een leeg veld in het bestand wist nooit iets. Verschilt alleen de schrijfwijze (hoofdletters, spaties, voorloopnullen, getal of tekst), dan telt de waarde als gelijk. Vooraf toont een rapport per kolom en per waarde wat er verandert; daar kies je welke nieuwe waarden je overneemt. Het rapport is op te slaan als Excel en blijft tot je een andere lijst opent onder Koppelen > Laatste updaterapport staan. In de koppeling staat dit als `bijwerken: true`, met in `alleenAanvullen` de kolommen waar de oude waarde bij een verschil blijft. Bij een kaartlaag en de BAG staan gelijke kolommen eerst uit, omdat namen als "naam" en "id" daar vaak iets anders betekenen.
- **Koppelen op ligging** (`maakZoeker`, `liggingIndex`): heeft het bestand of de kaartlaag geometrie, dan kan een join of relatie ook op ligging, vastgelegd als `ligging: {"afstand": meters}` in plaats van `sleutels`. Afstand 0: een punt in het pand uit de lijst ligt in het vlak, of andersom. Buurpanden die alleen een muur delen, tellen dan niet mee. Groter dan 0: alles binnen die afstand, dichtstbijzijnde eerst. De lijst heeft locaties nodig; ontbreken die, dan haalt "Locaties ophalen uit de BAG" ze op (`haalBagLocaties`, vastgelegd als koppeling met `alleenLocatie`). Staat een toevoeging niet in de BAG, dan telt een ander adres op hetzelfde huisnummer.
- **Relatie**: de rijen blijven apart. De lijst krijgt een aantalkolom; een klik daarop of het detailvenster toont de gekoppelde rijen, één rij als formulier en meer rijen als tabel. Spatie of Esc sluit alles. Beheer via Koppelen > Relaties beheren.
- **Opnieuw uitvoeren** (`voerKoppelingUit`): elke koppeling wordt vastgelegd in `koppelingen`. Opent een nieuw bestand, dan staat bovenaan het configuratiescherm "Koppelingen uitvoeren (n)". BAG en WFS gaan vanzelf, na elkaar; een bestand kies je zelf. Op een lijst waar de koppeling al op is uitgevoerd, worden de kolommen of relatie ververst. `lijstPatroon` naast `lijst` in een sleutel is een regexp voor als de kolom anders heet.
- **BAG**: via de WFS van PDOK, op pand- of verblijfsobject-ID of op postcode + huisnummer. Nummeraanduiding-ID's staan niet in die WFS. De velden `lat`, `lon`, `rd_x` en `rd_y` rekent de viewer zelf uit de geometrie; bij een pand is dat een punt in het pand (RD ongeveer 1 m nauwkeurig).
- **Kaartlaag (WFS)**: alles tot een maximum, binnen het kaartbeeld, of alleen wat bij de lijst hoort. De server moet GeoJSON leveren en CORS toestaan.
- **GeoJSON**: openen, koppelen en exporteren. RD-coördinaten worden omgerekend (ongeveer 1 m nauwkeurig). Geometrie hangt als `__geom` aan de rij en telt niet als kolom.
- **Kaart** (Leaflet 1.9.4, inline): Lijst / Beide / Kaart, volgt de filters, maximaal 20.000 objecten. Onder zoomniveau 15 staan vlakken als punt.

## Bestanden opslaan

Alle bestanden die de viewer maakt (exports, Excel per regel, HTML, manifest) gaan via `bewaarBestand`. In Chrome en Edge kies je eerst map en bestandsnaam (`showSaveFilePicker`), daarna wordt het bestand gemaakt. Andere browsers zetten het bij de downloads. De browser onthoudt de laatste map apart voor exports, HTML-bestanden en manifesten. Lukt kiezen niet (niet ondersteund of geblokkeerd, bv. door IT-beleid), dan gaat het bestand naar de downloadmap en meldt de viewer één keer per sessie de reden.

## Buildnummer

Naast de titel staat het buildnummer (`.build-nr` in de HTML). Hoog het op bij elke publicatie. Een opgeslagen HTML houdt het nummer van de viewer waarmee hij is gemaakt.

## Link met voorvoegsel

Op het configuratiescherm kan elke kolom als link getoond worden: de waarde komt achter een instelbaar voorvoegsel (bv. een SharePoint-map), of op de plek van `{waarde}`. Spaties en leestekens worden gecodeerd, `/` en `\` blijven mapgrenzen. Alleen `http(s)`. In het manifest: `linkVoorvoegsel` onder `velden`.

Een **relatie** toont in de lijst standaard het aantal gekoppelde rijen. Op het configuratiescherm kies je bij "cel toont" een kolom uit de gekoppelde rijen: de lijst toont dan hooguit drie verschillende waarden, met een knop voor de rijen zelf. Eén kolom van de relatie kan een link met voorvoegsel zijn, ook in de details en het relatievenster. In het manifest, onder de aantalkolom: `"velden": {"Mappen (aantal)": {"relatieToont": "mapnaam", "relatieLinkKolom": "mapnaam", "linkVoorvoegsel": "https://.../"}}`. Zoeken, filteren, sorteren en exporteren gebruiken nog het aantal.

## Beperkte viewer

Een keuze bij Opslaan als HTML (`payload.beperkt`, `body.beperkt`). De ontvanger kan zoeken, filteren, bewaarde weergaven kiezen, exporteren, kolommen aanpassen en bestanden, BAG en WFS koppelen. Elementen met de klasse `alleen-volledig` zijn dan verborgen. Dit is geen beveiliging: data en manifest zitten in het bestand, tenzij versleuteld.

## Veiligheid en privacy
- **Geen eigen kennis of data.** De viewer bevat geen gegevens of veldnamen van een organisatie; die staan in het manifest.
- **Geen externe bestanden.** SheetJS 0.20.3 (van cdn.sheetjs.com; de versie op npm is verouderd en heeft bekende lekken) en Leaflet 1.9.4 zitten in het HTML-bestand. Bij het openen wordt niets van internet gehaald.
- **Netwerkverkeer** is er alleen voor kaartbeelden (PDOK, of OpenStreetMap als je dat kiest) en voor BAG en kaartlagen die je koppelt. Kaartbeelden verraden welk gebied je bekijkt; koppelen stuurt de sleutels of het gebied naar de bron. Alleen https, zonder cookies en zonder verwijzend adres.
- **Content-Security-Policy.** De browser voert alleen de drie ingebouwde scripts uit, herkend aan hun controlegetal. Draai daarom na elke wijziging aan een script `python3 csp-bijwerken.py`; `--controle` meldt of het klopt. Ook een opgeslagen viewer heeft deze bescherming.
- **CSV.** Tekst die Excel als formule zou uitvoeren, krijgt een apostrof ervoor.
- **Opgeslagen HTML en export** bevatten ook verborgen kolommen; opgeslagen HTML bevat ook weggefilterde rijen.
- **Browseropslag.** Alleen het manifest (met eventuele API-sleutels) wordt onthouden, in `localStorage`. Andere pagina's op hetzelfde webadres kunnen daarbij. Manifest > Neutraal wist het.

## Versleuteld opslaan

Bij Opslaan als HTML kunnen het manifest en de data met een wachtwoord worden versleuteld (PBKDF2-SHA256, 600.000 iteraties, AES-GCM-256). Een kwijtgeraakt wachtwoord is niet te herstellen. Wie het wachtwoord heeft, kan ook de API-sleutels zien.

## Architectuur

```
excel-viewer.html
├── SheetJS en Leaflet (inline)
├── CSS
├── HTML body: 3 schermen + dialogen
└── Applicatie-JS: IIFE met alle logica
```

### Bestandsgrootte
Het bestand is ~1,5 MB doordat **SheetJS/xlsx.js** en **Leaflet** inline staan. Dit maakt het bestand volledig zelfstandig — geen CDN of externe dependencies.

## Drie schermen (flow)

| Scherm | Element | Doel |
|--------|---------|------|
| **1. Upload** | `#dropScreen` | Drag & drop of bestandskiezer. Ondersteunt `.xlsx`, `.xls`, `.csv`, `.geojson`, `.json` en `.js`. Keuze horizontaal/verticaal tabelindeling. |
| **2. Configuratie** | `#configScreen` | Per kolom instellen: doorzoekbaar, facetfilter (ja/nee + type), zichtbaar in tabel. Rij-groepering en kleurprofiel kiezen. |
| **3. Viewer** | `#viewerScreen` | Twee-paneel layout: links facetfilters, rechts datatable met zoekbalk, sortering, paginering en groepering. |

## Kernfeatures

### Bestand inlezen (`handleFile`, `loadSheet`)
- Leest het bestand via `FileReader.readAsArrayBuffer`
- Parst met `XLSX.read()` (SheetJS) naar een workbook, via `readWorkbookBytes`
- **CSV-tekenset**: CSV's worden eerst zelf gedecodeerd — UTF-8 als dat geldig is, anders Windows-1252 (oudere Excel-export) — zodat accenten (é, ë, ï) goed doorkomen, ook zonder BOM
- **CSV-waarden**: getallen en datums worden Nederlands gelezen (`1.234,5`, `31-12-2024`, ook `2024-12-31`); de decimale komma of punt wordt per kolom bepaald. Een kolom met cijferreeksen met een nul vooraan of van meer dan 15 cijfers (KvK-nummers, BAG-ID's) blijft tekst
- Bij meerdere tabbladen: sheet-picker
- Ondersteunt **verticale tabellen** (veldnamen in kolom A) via `transposeMatrix()`
- Automatische **header-detectie** (`findHeaderRowIndex`): van de regels die op kolomkoppen lijken, wint die met de meeste gevulde cellen. Zo worden lege regels, titels en uitlegregels boven de eigenlijke header overgeslagen
- **Uitleg boven kolomkoppen** (`findColumnDescriptions`): tekst in de regels boven de headerrij wordt de toelichting (`description`) van de kolom eronder, ook via samengevoegde cellen. Titels (een samengevoegde cel over (bijna) de hele breedte, of een losse cel verder boven de koppen) tellen niet mee. De toelichting verschijnt als tooltip op de kolomkop (stippellijn), bij het facet, in het detailvenster en in het configuratiescherm, en gaat mee in de opgeslagen HTML
- **Headerregel zelf kiezen**: op het configuratiescherm staat "Kolomnamen staan op" met de eerste 30 gevulde regels (Excel-regelnummer of, bij verticale tabellen, kolomletter, plus een voorbeeld van de inhoud). Een keuze leest het tabblad opnieuw in (`headerRowChoice`); een nieuw bestand, ander tabblad of andere tabelindeling zet hem terug op automatisch. Alleen beschikbaar zolang het oorspronkelijke bestand geladen is, niet in een opgeslagen HTML-viewer
- Converteert cellenmatrix naar array-of-objects (`rawRows`) via `sheetToRows` (gedeeld door openen en "Bestand toevoegen")

### Foto's (`extractWorkbookImages`, `sheetToRows`)
SheetJS (gratis versie) negeert afbeeldingen, dus die leest de app zelf uit het xlsx-zipbestand:
- **Zwevende foto's**: `xl/workbook.xml` → tabblad → `<drawing>` → `xl/drawings/drawingN.xml` → ankers (`twoCellAnchor`/`oneCellAnchor`) → `xl/media/*`
- **Excel 365 "Afbeelding in cel"** (`buildInCellImageLookup`): cel met `vm="N"` → `metadata.xml` (valueMetadata → futureMetadata XLRICHVALUE) → `richData/rdrichvalue.xml` (sleutel `_rvRel:LocalImageIdentifier` volgens `rdrichvaluestructure.xml`) → `richData/richValueRel.xml` → `xl/media/*`. De `#VALUE!`-plaatshouder in die cellen wordt leeggemaakt
- Elke foto wordt gekoppeld aan de rij en kolom van zijn linkerbovenhoek (ook bij verticale tabellen). Staat die kolom buiten de tabel, dan komt hij in een kolom "Foto"
- Opslag: per rij in een **niet-enumereerbare** eigenschap `__images` (`{kolomnaam: [{fileName, ext, mime, descr, bytes, url}]}`), zodat foto's niet meetellen als kolom, in zoeken, facetten of de gewone export
- Weergave: miniatuur (48px) in de tabel, groot in het detailvenster. Formaten die de browser niet kan tonen (EMF/WMF/TIFF) verschijnen als bestandsnaam
- Filter: een pure fotokolom krijgt het facet "Met foto / Zonder foto" (`presence`)
- **Excel per regel**: foto's komen als losse bestanden naast het Excel-bestand in de ZIP (`aap.xlsx` + `aap.jpeg`, bij meerdere `aap (foto 2).jpeg`); de fotocel bevat de bestandsnaam
- **Opslaan als HTML**: foto's gaan base64-gecodeerd mee in `images` van de payload (het bestand wordt dus groter) en worden bij openen hersteld
- **Bestand toevoegen**: foto's gaan mee bij rijen toevoegen en bij kolommen koppelen (voor de nieuwe kolommen)
- Niet ondersteund: foto's in .xls/.csv en webafbeeldingen via de IMAGE()-functie (die staan niet in het bestand)

### Kolomdetectie (`detectColumns`)
Analyseert alle waarden per kolom en detecteert automatisch:

| Wat | Hoe |
|-----|-----|
| **Datatype** | getal / datum / boolean / tekst |
| **E-mailadressen** | user@domein.nl → facetfilter op domeinnaam |
| **URL's** | http(s)/www → klikbare links |
| **Kenmerken** | uit het manifest: energielabel, bouwjaar, BAG-ID, bedrag, ... |
| **Komma-gescheiden waarden** | "waarde1, waarde2" → multi-select facet |
| **Basis(specificatie)** | "woning (boven)" → parts-facet |
| **Adresvelden** | uit het manifest (`adres`) → samengesteld adres |

### Facetfilters (`buildFacetPanel`, `renderFacetBody`)
Zes facet-typen:

| Type | Werking |
|------|---------|
| `values` | Checkbox-lijst van unieke waarden met tellingen |
| `multi` | Voor komma-gescheiden waarden: elke token apart filterbaar |
| `range` | Min/max slider (numeriek of datum), met preset-knoppen (bv. bouwjaarklassen) |
| `buckets` | Voorgedefinieerde periodeklassen als checkboxes (bv. bouwjaarklassen met beschrijving, of "Mini/Klein/Groot" voor aantal woningen). Klassen komen uit het manifest |
| `parts` | Basis + specificatie apart filterbaar ("woning (boven)" → filter op "woning" of op "boven") |
| `emailDomain` | Extraheert het domein uit e-mailadressen (bv. "jan@gmail.com" → "gmail.com") en toont als checkbox-lijst |

Facetten tonen **live tellingen** die meebewegen met andere actieve filters (cross-filter). Elk facet heeft een zoekbalk, in-/uitklapbaar, en een "wis"-knop.

**Edit-modus** (potlood-icoon): facetten toevoegen, verwijderen, of van type veranderen. Standaard verborgen om het filterpaneel opgeruimd te houden.

**Supergroepen**: facetten worden gegroepeerd weergegeven (bv. "Locatie", "Gebouw", "Energie") op basis van de `customGroup`/`groupLevel`-configuratie of de automatische `computeDisplayGroups()`-classificatie.

### Zoeken
- Vrije-tekst zoeken over alle als `searchable` gemarkeerde kolommen
- Voorberekende zoekindex (`searchIndex`: Map van rij → lowercase haystack)
- **Debounce** met visuele feedback (border kleurt groen tijdens wachttijd)
- Zoektermen worden gehighlight in de tabel (`<mark>`)

### Sorteren
- Klik op kolomkop: oplopend → aflopend → uit
- Ondersteunt datum-, numerieke en tekst-sortering (NL collator)
- Gesorteerde resultaten worden gecached (`sortedRowsCache`)

### Rij-groepering (`buildRowTree`, `renderGroupedRows`)
- Max 3 niveaus hiearchische groepering (bv. plaats → straat → blok)
- Uitklapbare boomstructuur met `+`/`−` toggles
- Aggregatiekolom: toont `Aantal` per groep, plus gemiddeld energielabel als van toepassing
- Progress-overlay bij grote groepen (>400 rijen)
- Cache op groepenboom (`groupTreeCache`) om onnodige herberekening te voorkomen

### Toetsenbordnavigatie
- **Pijltjes omhoog/omlaag**: navigeren door rijen
- **Pijl rechts**: groep uitklappen (of naar eerste kind)
- **Pijl links**: groep inklappen (of naar bovenliggende groep)
- **Spatie**: rijdetail-popup openen/sluiten
- **Esc**: popup sluiten
- Focus wordt hersteld na in-/uitklappen via `pendingFocusChildPath`

### Rijdetail-popup (`openDetailPopup`)
- Toont alle velden van de gefocuste rij in een modal
- Navigeerbaar met pijltjes (vorige/volgende rij)
- Opent ook voor groepsrijen (toont dan aggregatie-info)

### Paginering
- Standaard 50 rijen per pagina (`PAGE_SIZE`)
- Sorteren bij groepering sorteert ook de groepen zelf, op de waarde die de groepsrij toont (gedeelde waarde of gemiddelde). "Gemengd" en leeg staan achteraan. Een klik op de kop "Aantal" sorteert op groepsgrootte
- Aparte paginering voor platte en gegroepeerde weergave
- De kolom "Aantal" bij groeperen kan uit via het menu Kolommen; het aantal staat dan achter de groepsnaam
- "Alles uitklappen" / "Alles inklappen" knoppen bij groepering

## Menubalk (Excel-stijl)

| Menu | Item | Functie |
|------|------|---------|
| **Bestand** | Open... | Nieuw bestand laden (reset alles) |
| | Bestand toevoegen... | Extra bestand samenvoegen met huidige data (zie *Koppelen en kaart*) |
| | Opslaan als HTML | Download standalone HTML met data + config erin |
| | Export → Excel/CSV/JSON | Exporteert huidige (gefilterde) data |
| | Excel per regel... | Exporteert elke (gefilterde) rij als apart .xlsx-bestand in een ZIP (zie *Excel per regel*) |
| **Weergave** | Kolommen aanpassen | Terug naar configuratiescherm |
| | Filters aanpassen | Zet facet-edit-modus aan |
| | Berekende kolommen... | Kolommen met een formule toevoegen, wijzigen of verwijderen |
| | Opslaan | Alias voor "Opslaan als HTML" |

### "Opslaan als HTML" (`buildConfiguredHtmlString`)
Slaat een complete kopie van de pagina op (`PRISTINE_HTML`, vastgelegd bij laden) met de huidige data + configuratie geserializeerd in het `#embeddedData` script-element. Bij heropenen wordt dit herkend door `tryRestoreEmbeddedData()` en springt de app direct naar de viewer.

## Export (`exportAs`)
- **XLSX**: maakt nieuw workbook via SheetJS
- **CSV**: met UTF-8 BOM (zodat Excel NL-tekens goed leest); datums als `jjjj-mm-dd`
- **JSON**: pretty-printed
- **GeoJSON**: rijen met hun geometrie
- Exporteert altijd de **gefilterde** rijen

### Excel per regel

Via **Bestand → Excel per regel...** wordt elke gefilterde rij als apart `.xlsx`-bestand geëxporteerd, gebundeld in een ZIP-download. Een dialog biedt twee layout-opties:

| Layout | Structuur |
|--------|-----------|
| **Horizontaal** | Veldnamen in rij 1, waarden in rij 2 (standaard tabelformaat) |
| **Verticaal** | Veldnamen in kolom A, waarden in kolom B (key-value kaart) |

Via **Bestandsnaam uit veld** kies je welke kolom de bestandsnaam levert (standaard een kolom met naam/titel, anders adres; of "alleen volgnummer"). Lege waarden vallen terug op het volgnummer, dubbele namen krijgen een suffix (`naam (2).xlsx`) en tekens die niet in bestandsnamen mogen worden vervangen door `_`. De ZIP wordt client-side opgebouwd met een inline ZIP-builder (`buildZip`, `crc32`) — geen externe library nodig.

## Kleurprofielen (`THEME_PROFILES`)

5 profielen die de CSS-variabelen `--accent`, `--accent-light`, `--accent-dark` overschrijven:

| Profiel | Accent |
|---------|--------|
| Groen (standaard) | `#1f8a5f` |
| Blauw | `#3457d5` |
| Grijs | `#55606b` |
| Oranje | `#d9730d` |
| Rood | `#c0392b` |

Keuze wordt opgeslagen in het HTML-export-bestand.

## State-variabelen

| Variabele | Type | Doel |
|-----------|------|------|
| `rawRows` | `object[]` | Alle rijen als key-value objecten |
| `columns` | `object[]` | Kolommetadata (type, uniques, min/max, suggest-flags) |
| `fieldConfig` | `object` | Per kolom: searchable, facet, visible, facetType, renderAs*, etc. |
| `facetState` | `object` | Per facet: `Set` van geselecteerde waarden of `{min,max}` |
| `searchQuery` | `string` | Huidige zoektekst |
| `sortState` | `{col, dir}` | Huidige sortering |
| `groupExpandedPaths` | `Set` | Paden van uitgeklapte groepen |
| `navigableRows` | `array` | Platte lijst van gerenderde rijen voor toetsenbordnavigatie |
| `themeProfile` | `string` | Actief kleurprofiel |

## CSS-architectuur

- **CSS-variabelen** op `:root` voor kleuren, border-radius
- **Excel (Windows) look**: `#viewerScreen` overschrijft met `--xl-*` variabelen (Calibri font, grid-borders)
- **Sticky headers**: kolomkoppen en rijnummers blijven zichtbaar bij scrollen
- **Responsive**: geen mobile-specifieke breakpoints (desktop-first, facetpaneel is fixed 260px breed)

## Beperkingen / aandachtspunten

- **Geen dark mode**: alleen light theme
- **Geen undo/redo** in configuratie
- **Geen virtual scrolling**: bij zeer grote bestanden (>10k rijen) kan rendering traag worden (paginering mitigeert dit)
- **Geen webworker**: parsing en filtering draaien op de main thread (met `nextTick`-scheduling voor UI-updates)
- **Single-file**: alle code in 1 HTML-bestand, geen build-stap, geen modules
- **Geen i18n**: interface is volledig Nederlands
