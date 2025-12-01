#ifndef ANIMALS_H
#define ANIMALS_H

struct Animal {
  int number;
  const char* name;
  const char* fact;
  const byte* pattern; // 8x8 pixel art
};

// Simplified pixel art (8x8) for each animal
const byte lionPattern[8] = { B00011000, B00111100, B01111110, B11111111, B11111111, B01100110, B01100110, B00000000 };
const byte unicornPattern[8] = { B00001000, B00011100, B00111110, B01111111, B11111111, B01111110, B00111100, B00011000 };
const byte elephantPattern[8] = { B00011100, B00111110, B01111111, B11111111, B11100000, B11100000, B01100000, B00100000 };
const byte dragonPattern[8] = { B00011000, B00111100, B01111110, B11111111, B11111111, B01100110, B00100100, B00011000 };
const byte whalePattern[8] = { B00011100, B00111110, B01111111, B11111111, B11111111, B01111110, B00111100, B00011000 };
// Add more patterns (simplified here for brevity)
const byte defaultPattern[8] = { B00000000, B00000000, B00011000, B00111100, B00111100, B00011000, B00000000, B00000000 };

// Array of 50 animals
const Animal animals[] = {
  {1, "Lion", "King of the jungle, roars up to 5 miles away.", lionPattern},
  {2, "Unicorn", "Mythical horse with a magical horn.", unicornPattern},
  {3, "Elephant", "Largest land animal, never forgets.", elephantPattern},
  {4, "Dragon", "Breathes fire, guards treasures.", dragonPattern},
  {5, "Blue Whale", "Biggest animal ever, heart weighs as much as a car.", whalePattern},
  {6, "Phoenix", "Reborn from ashes, symbolizes renewal.", defaultPattern},
  {7, "Tiger", "Striped predator, can leap 30 feet.", defaultPattern},
  {8, "Griffin", "Mythical lion-eagle, guards sacred sites.", defaultPattern},
  {9, "Panda", "Loves bamboo, has a pseudo-thumb.", defaultPattern},
  {10, "Kraken", "Giant sea monster, sinks ships.", defaultPattern},
  {11, "Bald Eagle", "Symbol of freedom, sees 8x better than humans.", defaultPattern},
  {12, "Manticore", "Lion body, scorpion tail, loves chaos.", defaultPattern},
  {13, "Giraffe", "Tallest animal, neck up to 6 feet long.", defaultPattern},
  {14, "Yeti", "Elusive snow creature, Himalayan legend.", defaultPattern},
  {15, "Cheetah", "Fastest land animal, 0-60 mph in 3 seconds.", defaultPattern},
  {16, "Chimera", "Fire-breathing lion-goat-snake hybrid.", defaultPattern},
  {17, "Dolphin", "Highly intelligent, uses echolocation.", defaultPattern},
  {18, "Basilisk", "Serpent king, deadly stare.", defaultPattern},
  {19, "Polar Bear", "Largest bear, swims 60 miles non-stop.", defaultPattern},
  {20, "Pegasus", "Winged horse, soars through clouds.", defaultPattern},
  {21, "Red Panda", "Not a panda, loves to climb trees.", defaultPattern},
  {22, "Sphinx", "Riddle-loving lion with human head.", defaultPattern},
  {23, "Kangaroo", "Hops at 40 mph, carries joey in pouch.", defaultPattern},
  {24, "Minotaur", "Bull-headed maze dweller.", defaultPattern},
  {25, "Owl", "Silent flyer, 270-degree head turn.", defaultPattern},
  {26, "Cerberus", "Three-headed dog, guards underworld.", defaultPattern},
  {27, "Giant Panda", "Black-and-white bear, eats 40 lbs of bamboo daily.", defaultPattern},
  {28, "Hydra", "Multi-headed serpent, regrows heads.", defaultPattern},
  {29, "Humpback Whale", "Sings complex songs, migrates 5,000 miles.", defaultPattern},
  {30, "Centaur", "Half-human, half-horse archer.", defaultPattern},
  {31, "Komodo Dragon", "Largest lizard, venomous bite.", defaultPattern},
  {32, "Banshee", "Wailing spirit, foretells doom.", defaultPattern},
  {33, "Gorilla", "Strongest primate, lives in family groups.", defaultPattern},
  {34, "Siren", "Sings to lure sailors to their doom.", defaultPattern},
  {35, "Bald Eagle", "Dives at 100 mph to catch fish.", defaultPattern},
  {36, "Chupacabra", "Reptilian creature, attacks livestock.", defaultPattern},
  {37, "Sloth", "Slowest mammal, sleeps 20 hours a day.", defaultPattern},
  {38, "Mermaid", "Half-human, half-fish, sings enchantingly.", defaultPattern},
  {39, "Rhinoceros", "Charges at 30 mph, horn made of keratin.", defaultPattern},
  {40, "Goblin", "Mischievous creature, loves shiny objects.", defaultPattern},
  {41, "Peacock", "Displays vibrant tail feathers to attract mates.", defaultPattern},
  {42, "Troll", "Hides under bridges, fears sunlight.", defaultPattern},
  {43, "Orca", "Apex predator, hunts in pods.", defaultPattern},
  {44, "Vampire Bat", "Drinks blood, can run on ground.", defaultPattern},
  {45, "Snow Leopard", "Leaps 50 feet, lives in icy mountains.", defaultPattern},
  {46, "Loch Ness Monster", "Elusive lake creature, long neck.", defaultPattern},
  {47, "Honey Badger", "Fearless, fights off lions.", defaultPattern},
  {48, "Fairy", "Tiny winged being, grants wishes.", defaultPattern},
  {49, "Crocodile", "Death roll to subdue prey, 3,000-lb bite.", defaultPattern},
  {50, "Bigfoot", "Mysterious forest giant, leaves huge footprints.", defaultPattern}
};

#endif