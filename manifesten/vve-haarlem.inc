{
  "xviewerManifest": 1,
  "naam": "VvE-data Haarlem",
  "omschrijving": "Kennis over VvE- en vastgoedvelden: energielabels, bouwjaarklassen, BAG-ID's, adressen, het Haarlemse warmteprogramma en gebiedsindeling. Alle herkenning gaat met reguliere expressies op kolomnaam en/of waarde (hoofdletters tellen niet mee).",
  "kenmerken": {
    "bagId": {
      "label": "BAG-ID",
      "waarde": "^\\d{16}$",
      "getalAanvullen": 16,
      "minAandeel": 0.7,
      "categorie": "identificatie",
      "zichtbaar": true,
      "sleutel": true,
      "weergave": {
        "soort": "link",
        "url": "https://adresverkenner.nl?bagid={waarde}",
        "toevoegingen": [
          {
            "kolom": "^(plaats|woonplaats|stad|gemeente|city)$",
            "waarde": "^haarlem$",
            "tekst": "&haarlem"
          }
        ]
      }
    },
    "energielabel": {
      "label": "Energielabel",
      "kolomnaam": "energie\\s*label|energieklasse|energie[\\s_-]*index|\\bepc\\b",
      "nietKolomnaam": "^(toevoeging|huisletter|huisnummertoevoeging|hnr[_-]?toev(oeging)?|blok(letter)?|serie|categorie|klasse)$",
      "waarde": "^(A\\+{0,4}|[B-G])$",
      "waardeVereist": "\\+",
      "minAandeel": 0.7,
      "type": "tekst",
      "categorie": "bouwkundig",
      "groepswaarde": "gemiddelde",
      "volgorde": "badges",
      "weergave": {
        "soort": "badge",
        "badges": [
          {
            "waarde": "A++++",
            "achtergrond": "#00843D",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "A+++",
            "achtergrond": "#009645",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "A++",
            "achtergrond": "#00A651",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "A+",
            "achtergrond": "#2EAD4B",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "A",
            "achtergrond": "#4CAF50",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "B",
            "achtergrond": "#8BC34A",
            "tekstkleur": "#1b1f24"
          },
          {
            "waarde": "C",
            "achtergrond": "#CDDC39",
            "tekstkleur": "#1b1f24"
          },
          {
            "waarde": "D",
            "achtergrond": "#FFEB3B",
            "tekstkleur": "#1b1f24"
          },
          {
            "waarde": "E",
            "achtergrond": "#FFB300",
            "tekstkleur": "#1b1f24"
          },
          {
            "waarde": "F",
            "achtergrond": "#FB8C00",
            "tekstkleur": "#ffffff"
          },
          {
            "waarde": "G",
            "achtergrond": "#E53935",
            "tekstkleur": "#ffffff"
          }
        ]
      }
    },
    "bouwjaar": {
      "label": "Bouwjaar",
      "kolomnaam": "bouwjaar|bouwperiode",
      "nietKolomnaam": "jaartal|boekjaar|belastingjaar|peiljaar|verslagjaar|^jaar$|oprichting|opgericht|postcode|datum|nummer|\\bnr\\b|\\bid\\b|code",
      "waarde": "^(1[7-9]\\d\\d|20\\d\\d)$",
      "splitsen": "[,;]",
      "minAandeel": 0.7,
      "categorie": "bouwkundig",
      "facet": "klassen",
      "klassen": [
        {
          "label": "Voor 1925",
          "max": 1924,
          "omschrijving": "Geen spouw, geen isolatie, houten vloeren"
        },
        {
          "label": "1925-1945",
          "min": 1925,
          "max": 1945,
          "omschrijving": "Vaak wel spouw, geen isolatie, houten vloeren"
        },
        {
          "label": "1945-1975",
          "min": 1946,
          "max": 1975,
          "omschrijving": "Spouw, nauwelijks isolatie, betonnen vloeren"
        },
        {
          "label": "1975-1987",
          "min": 1976,
          "max": 1987,
          "omschrijving": "Eerste isolatie-eisen, deels dubbelglas"
        },
        {
          "label": "1987-1992",
          "min": 1988,
          "max": 1992,
          "omschrijving": "Redelijke isolatie"
        },
        {
          "label": "1992-2000",
          "min": 1993,
          "max": 2000,
          "omschrijving": "Hogere isolatienormen"
        },
        {
          "label": "2000-2014",
          "min": 2001,
          "max": 2014,
          "omschrijving": "Goede isolatie"
        },
        {
          "label": "2014-2021",
          "min": 2015,
          "max": 2021,
          "omschrijving": "Zeer goede isolatie"
        },
        {
          "label": "Na 2021",
          "min": 2022,
          "omschrijving": "BENG, zeer hoge isolatie"
        }
      ]
    },
    "aantalWoningen": {
      "label": "Aantal woningen",
      "kolomnaam": "aantal[\\s_-]*(woningen|eenhe(id|den))|woningen[\\s_-]*aantal",
      "categorie": "bouwkundig",
      "facet": "klassen",
      "klassen": [
        {
          "label": "Mini (1-2)",
          "min": 1,
          "max": 2
        },
        {
          "label": "Klein (3-7)",
          "min": 3,
          "max": 7
        },
        {
          "label": "Groot (≥8)",
          "min": 8
        }
      ]
    },
    "geld": {
      "label": "Bedrag",
      "kolomnaam": "prijs|bedrag|kosten|waarde|omzet|huur|koopsom|koopprijs|salaris|budget|tarief|inkoop|verkoop|marge|winst|\\bwoz\\b|vergoeding|premie|\\brente\\b",
      "type": "getal",
      "categorie": "financieel",
      "weergave": {
        "soort": "valuta",
        "valuta": "EUR"
      }
    },
    "warmteprogramma": {
      "label": "Warmteprogramma",
      "kolomnaam": "^warmte[\\s_-]*(programma|oplossing|optie|strategie)$",
      "categorie": "warmte",
      "facet": "multi",
      "volgorde": "badges",
      "weergave": {
        "soort": "badge",
        "badges": [
          {
            "patroon": "^MT\\b",
            "tekst": "MT-warmtenet",
            "omschrijving": "Middentemperatuur warmtenet",
            "achtergrond": "#C62828",
            "tekstkleur": "#ffffff"
          },
          {
            "patroon": "^ZLT\\b",
            "tekst": "ZLT-warmtenet",
            "omschrijving": "Zeer lage temperatuur warmtenet",
            "achtergrond": "#EF6C00",
            "tekstkleur": "#ffffff"
          },
          {
            "patroon": "^Individueel\\b",
            "tekst": "Individueel",
            "omschrijving": "Eigen oplossing, zoals een warmtepomp",
            "achtergrond": "#1565C0",
            "tekstkleur": "#ffffff"
          },
          {
            "patroon": "^Onderzoek\\b",
            "tekst": "Onderzoek",
            "omschrijving": "Nog in onderzoek",
            "achtergrond": "#6A1B9A",
            "tekstkleur": "#ffffff"
          },
          {
            "patroon": "^nvt\\b",
            "tekst": "n.v.t.",
            "achtergrond": "#9E9E9E",
            "tekstkleur": "#ffffff"
          }
        ]
      }
    },
    "warmteTijdvak": {
      "label": "Tijdvak warmteprogramma",
      "kolomnaam": "warmte[\\s_-]*(programma)?[\\s_-]*tijdvak|^tijdvak$",
      "categorie": "warmte",
      "volgorde": "badges",
      "weergave": {
        "soort": "badge",
        "badges": [
          {
            "patroon": "nu en 20(27|28)",
            "achtergrond": "#B71C1C",
            "tekstkleur": "#ffffff",
            "omschrijving": "Binnen 5 jaar"
          },
          {
            "patroon": "2028 en 2030",
            "achtergrond": "#E64A19",
            "tekstkleur": "#ffffff",
            "omschrijving": "Binnen 5 jaar"
          },
          {
            "patroon": "2030 en 2035",
            "achtergrond": "#F9A825",
            "tekstkleur": "#1b1f24"
          },
          {
            "patroon": "^na 20\\d\\d",
            "achtergrond": "#7CB342",
            "tekstkleur": "#1b1f24"
          },
          {
            "patroon": "^nvt$",
            "tekst": "n.v.t.",
            "achtergrond": "#9E9E9E",
            "tekstkleur": "#ffffff"
          }
        ]
      }
    }
  },
  "categorieen": [
    {
      "sleutel": "identificatie",
      "label": "Identificatie / technisch",
      "kolomnaam": [
        {
          "patroon": "ID$",
          "hoofdletters": true
        },
        "^(id|code|uuid|guid)$",
        "(^|[\\s_-])(id|code|uuid|guid|sleutel|referentie|ref)($|[\\s_-])",
        "identificatie"
      ],
      "ingeklapt": true,
      "verborgen": true
    },
    {
      "sleutel": "adres",
      "label": "Adres",
      "kolomnaam": "straat|huisnummer|toevoeging|postcode|plaats|woonplaats|gemeente|adres|\\bstad\\b"
    },
    {
      "sleutel": "financieel",
      "label": "Financieel"
    },
    {
      "sleutel": "bouwkundig",
      "label": "Bouwkundig",
      "kolomnaam": "bouwjaar|energielabel|oppervlakte|\\bm2\\b|m²|woningtype|bouwperiode|aantal[\\s_-]*(woning|kamer|slaapkamer)|inhoud"
    },
    {
      "sleutel": "warmte",
      "label": "Warmte"
    }
  ],
  "adres": {
    "naam": "Adres (samengesteld)",
    "straat": "^(straat(naam)?|street)$",
    "huisnummer": "^(huisnummer|huisnr\\.?|nr\\.?|nummer|housenumber)$",
    "toevoeging": "^(toevoeging|huisletter|huisnummertoevoeging|hnr[_-]?toev(oeging)?)$",
    "postcode": "^(postcode|zip ?code)$",
    "plaats": "^(plaats|woonplaats|stad|gemeente|city)$",
    "losseVeldenVerbergen": true,
    "filterOp": [
      "postcode"
    ],
    "geenFilterOp": [
      "huisnummer",
      "toevoeging"
    ]
  },
  "kolommen": {
    "verbergen": "^huisvesver[\\s_-]?gebied$|^bouwinspecteur$|^parkeer|^etl|_id$|code$",
    "nietVerbergen": "^(postcode|zip ?code)$",
    "zoekveld": "zoek",
    "groeperenOp": [
      "statutair[e]?[\\s_-]*naam"
    ],
    "titel": [
      "vve",
      "naam",
      "name",
      "adres",
      "address",
      "titel",
      "title"
    ],
    "knopTekst": [
      {
        "kolomnaam": "dossier|map",
        "tekst": "Dossier"
      }
    ]
  },
  "hierarchieen": [
    {
      "naam": "Gebied",
      "niveaus": [
        "stadsdeel",
        "wijk",
        "buurt"
      ],
      "achtervoegsels": [
        "naam",
        "omschrijving"
      ]
    }
  ],
  "databestanden": {
    "VVE_KOPPELING": {
      "naam": "VvE-koppeling",
      "velden": {
        "i": "id",
        "vo": "verblijfsobject_id",
        "vi": "vve_identificatie",
        "v": "statutairenaam",
        "k": "kvknummer",
        "a": "aantal_woon_adr_in_vve",
        "an": "aantal_niet_woon_adr_in_vve",
        "ao": "aantal_overig_adr_in_vve",
        "tw": "totaal_woon_en_niet_woon_adr",
        "ar": "aantal_app_rechten",
        "bt": "basiseenheidtype",
        "hb": "hoogste_bouwlaag",
        "lb": "laagste_bouwlaag"
      }
    },
    "BAG_ADRESSEN": {
      "naam": "BAG-adressen",
      "sleutel": "verblijfsobject_id",
      "codes": "BAG_ADRESSEN_CODES",
      "velden": {
        "s": "straatnaam",
        "n": "huisnummer",
        "l": "huisletter",
        "t": "huisnummertoevoeging",
        "p": "postcode",
        "b": "buurt",
        "w": "wijk",
        "d": "stadsdeel",
        "o": "oppervlakte",
        "j": "bouwjaar_gerelateerd_pand",
        "m": "monumentale_status",
        "e": "energielabel",
        "gp": "gerelateerd_pand_id",
        "na": "nummeraanduiding_id",
        "bg": "binnen_beschermd_gezicht",
        "gd": "gebruiksdoel",
        "ep": "erfpacht",
        "wp": "warmteprogramma",
        "wt": "warmteprogramma_tijdvak",
        "we": "warmteprogramma_erfgoed",
        "z24": "woz2024",
        "z": "woz2025",
        "z25": "woz2026"
      }
    },
    "PANDID_WARMTEPROGRAMMA": {
      "naam": "Warmteprogramma",
      "sleutel": "gerelateerd_pand_id",
      "velden": [
        "warmteprogramma",
        "warmteprogramma_tijdvak",
        "warmteprogramma_erfgoed"
      ],
      "codes": {
        "0": "WP_WARMTE",
        "1": "WP_TIJDVAK"
      }
    },
    "WOZ_DATA": {
      "naam": "WOZ",
      "sleutel": "verblijfsobject_id",
      "velden": {
        "2024": "woz2024",
        "2025": "woz2025",
        "2026": "woz2026"
      }
    },
    "EP_DATA": {
      "naam": "Energielabels",
      "sleutel": "verblijfsobject_id",
      "velden": {
        "k": "energielabel"
      }
    },
    "PAND_HOOGTE_DATA": {
      "naam": "Panden 3D BAG",
      "sleutel": "gerelateerd_pand_id",
      "velden": {
        "h": "hoogte"
      }
    },
    "FUNDERING_DATA": {
      "naam": "Fundering",
      "sleutel": "gerelateerd_pand_id",
      "waarde": "fundering"
    },
    "KVK_LOOKUP": {
      "naam": "KvK-nummers",
      "sleutel": "vve_identificatie",
      "waarde": "kvknummer"
    },
    "VVE_MAPNAMEN": {
      "naam": "Mapnamen",
      "sleutel": "vve_identificatie",
      "waarde": "mapnaam"
    },
    "BESCHERMD_GEZICHT": {
      "naam": "Beschermd gezicht",
      "sleutel": "vve_identificatie",
      "waarde": "beschermd_gezicht"
    },
    "GESPIKKELD_DATA": {
      "naam": "Corporatiebezit",
      "sleutel": "vve_identificatie"
    },
    "VVE_DOSSIER_DATA": {
      "naam": "Dossier",
      "sleutel": "vve_identificatie"
    }
  },
  "sleutels": {
    "kolomnaam": "\\b(id|code|nummer|number|identificatie|sleutel|key|bagid|pandid|vbo|pand|ligplaats|standplaats|postcode|kvk)\\b"
  },
  "kaart": {
    "achtergrond": "pdok-brt",
    "kleurOp": "energielabel"
  },
  "bronnen": [
    {
      "naam": "BAG (PDOK)",
      "soort": "bag",
      "url": "https://service.pdok.nl/lv/bag/wfs/v2_0",
      "omschrijving": "Landelijke BAG: panden en verblijfsobjecten, op BAG-ID of postcode + huisnummer."
    },
    {
      "naam": "Adressen Haarlem (met warmteprogramma)",
      "soort": "wfs",
      "url": "https://data.haarlem.nl/geoserver/wfs",
      "laag": "gemeentehaarlem:bag_adres_RD",
      "sleutel": "bag_id",
      "omschrijving": "Open WFS van de gemeente (achter kaart.haarlem.nl): alle adressen met bouwjaar, energielabel, buurt/wijk/stadsdeel en warmteprogramma."
    },
    {
      "naam": "Funderingen Haarlem",
      "soort": "wfs",
      "url": "https://data.haarlem.nl/geoserver/wfs",
      "laag": "gemeentehaarlem:fundering_inventarisatie_pand",
      "sleutel": "pandidentificatie"
    },
    {
      "naam": "Alle lagen van de gemeente Haarlem",
      "soort": "wfs",
      "url": "https://data.haarlem.nl/geoserver/wfs",
      "omschrijving": "Kies zelf een laag uit de open WFS van de gemeente."
    }
  ],
  "bronnenBeperken": true,
  "toegestaneHosts": [
    "service.pdok.nl",
    "data.haarlem.nl",
    "kaart.haarlem.nl"
  ]
}
