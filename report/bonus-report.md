# گزارش بخش امتیازی — Order-Statistics Queries

**درس ساختمان داده — دکتر کوهزادی — پاییز ۱۴۰۵**

---

## ۱. هدف بخش

در کاتالوگ با `n` فیلم، دو پرسش می‌خواهیم:

- فیلم رتبه‌ی `k` بر اساس `rating` یا `views` چیست؟ (`MovieAtRank`)
- چند فیلم مقدار متریک‌شان در بازه‌ی `[low, high]` است و آن‌ها کدام‌اند؟ (`CountInRange`)

هدف این است که بدون مرتب‌سازی مجدد، پرسش‌ها در `O(log n)` پاسخ داده شوند. ساختار انتخاب‌شده **Augmented AVL** یا همان **Order-Statistics Tree** است. دو درخت جداگانه ساخته شده است: یکی با کلید `rating` و یکی با کلید `views`.

---

## ۲. ساختار پیاده‌سازی‌شده

هر گره شامل این فیلدهاست:

- `key`: مقدار متریک (rating یا views)
- `movieId` و اشاره‌گر به فیلم
- `height`: ارتفاع AVL
- `subtreeSize`: تعداد گره‌های زیردرخت، شامل خود گره
- `left` و `right`

`subtreeSize` بعد از هر Insert، Delete و هر Rotation دوباره محاسبه می‌شود:

```
subtreeSize = 1 + size(left) + size(right)
```

ترتیب درخت: مقدار متریک **نزولی** و در صورت مساوی بودن، id **صعودی**. بنابراین پیمایش in-order دقیقاً همان ترتیب رتبه‌بندی PDF است.

### نکته‌ی کلیدهای تکراری

در درخت `rating` طبق فرض PDF کلیدها یکتا هستند. اما در درخت `views` همه‌ی فیلم‌ها با `views = 0` شروع می‌کنند، پس کلید تکراری داریم. قاعده‌ی رتبه‌بندی می‌گوید در مساوی بودن متریک، فیلم با id کوچک‌تر رتبه‌ی بهتر دارد. به همین دلیل id فقط در زمان مساوی بودن کلید برای شکستن تساوی استفاده می‌شود؛ کلید اصلی همان متریک است.

---

## ۳. پیچیدگی عملیات

### MovieAtRank

در هر گره اندازه‌ی زیردرخت چپ را می‌خوانیم:

- اگر `k <= size(left)` به چپ می‌رویم.
- اگر `k == size(left) + 1` همین گره جواب است.
- در غیر این صورت به راست می‌رویم و `k` را به اندازه‌ی `size(left) + 1` کم می‌کنیم.

ارتفاع درخت AVL از مرتبه‌ی `O(log n)` است، پس `MovieAtRank` هم `O(log n)` است.

### CountInRange

تعداد مقادیر بزرگ‌تر یا مساوی `low` و تعداد مقادیر بزرگ‌تر از `high` را حساب می‌کنیم:

```
count = countGreaterEqual(low) - countGreaterThan(high)
```

هر دو شمارش در ارتفاع درخت انجام می‌شوند، پس تعداد در `O(log n)` به دست می‌آید. چاپ اعضای بازه با پیمایش هرس‌شده انجام می‌شود و `O(log n + m)` است که `m` تعداد اعضای بازه است.

### به‌روزرسانی

- `AddMovie`: درج در هر دو درخت، `O(log n)`.
- `DeleteMovie`: حذف از هر دو درخت، `O(log n)`.
- `WatchMovie`: چون `views` تغییر می‌کند، کلید قبلی از درخت views حذف و کلید جدید درج می‌شود؛ `O(log n)`.
- `UndoWatch`: چون `views` کم نمی‌شود، تغییری لازم نیست؛ `O(1)`.

فضای هر درخت `O(n)` است، پس دو درخت مجموعاً `O(n)` فضا می‌گیرند.

---

## ۴. مقایسه با دو روش دیگر

| روش | MovieAtRank | CountInRange | هزینه‌ی به‌روزرسانی (Add / Delete / تغییر views) | Space | انتخاب | دلیل |
|---|---|---|---|---|---|---|
| Augmented AVL | O(log n) | O(log n + m) | O(log n) | O(n) | ✓ | هر دو پرسش را در زمان لگاریتمی جواب می‌دهد و با تغییرات سیستم هم‌گام است. |
| مرتب‌سازی قبل از هر پرسش | O(n log n) | O(n log n + m) | O(1) برای تغییر آرایه، ولی هر پرسش گران است | O(n) | ✗ | برای هر پرسش کل فیلم‌ها را دوباره مرتب می‌کند؛ برای ۱۰۰٬۰۰۰ فیلم و پرسش‌های زیاد غیرعملی است. |
| Heap + Extract | O(n + k log n) | با اسکن O(n) یا با حذف‌های پی‌درپی O(n log n) و تخریب Heap | درج O(log n)، ولی حذف دلخواه و تغییر کلید سخت است | O(n) | ✗ | Heap فقط بیشینه را در دسترس می‌گذارد و رتبه یا پیمایش بازه را پشتیبانی نمی‌کند. |

### چرا روش مرتب‌سازی کامل مناسب نیست؟

اگر قبل از هر پرسش مرتب کنیم:

- `MovieAtRank` به `O(n log n)` تبدیل می‌شود، چون هر بار از صفر مرتب می‌کنیم.
- `CountInRange` هم `O(n log n + m)` می‌شود، چون اول باید کل کاتالوگ مرتب شود و بعد بازه اسکن شود.

در حالی که عملیات به‌روزرسانی سیستم (Add/Delete/Watch) زیاد است و پرسش‌ها هم تکراری‌اند، این روش بار زیادی روی هر پرسش می‌گذارد.

### چرا Heap + Extract برای CountInRange مشکل دارد؟

Heap فقط تضمین می‌کند که ریشه بیشینه‌ی کل است؛ بقیه‌ی گره‌ها ترتیب کامل ندارند. برای شمارش یا چاپ همه‌ی مقادیر یک بازه:

- اگر Heap را اسکن کنیم، باید همه‌ی `n` گره را ببینیم؛ `O(n)`.
- اگر بخواهیم از بزرگ به کوچک Extract کنیم، باید تا رسیدن به `low` ادامه دهیم. اگر `low` کوچک باشد، تقریباً همه‌ی `n` عنصر Extract می‌شوند: `O(n log n)`. همچنین این کار Heap را تخریب می‌کند و برای پرسش بعدی باید دوباره ساخته شود.
- برای چاپ رتبه‌ی هر فیلم در کل کاتالوگ، Heap هیچ اطلاعاتی از تعداد عناصر قبل از خودش ندارد.

پس Heap برای «رتبه» و «بازه» مناسب نیست و فقط برای «چند عنصر برتر» خوب است.

---

## ۵. خروجی تست‌های واقعی

تست‌های واحد این بخش در `tests/test_bonus.cpp` هستند. سناریوی ورودی/خروجی گزارش در
`tests/scenarios/bonus_report.in` و `tests/scenarios/bonus_report.out` قرار دارد.

### ورودی تست

```text
AddMovie 1 Interstellar SciFi 2014 8.6
AddMovie 2 Inception SciFi 2010 8.8
AddMovie 3 Tenet SciFi 2020 7.5
AddMovie 4 Dunkirk War 2017 7.8
AddMovie 5 Memento Thriller 2000 8.4
MovieAtRank 1 rating
MovieAtRank 3 rating
MovieAtRank 1 views
MovieAtRank 5 views
CountInRange rating 7.5 8.4
CountInRange rating 8.4 8.8
CountInRange rating 9.0 10.0
MovieAtRank 9 rating
CountInRange rating 9 5
MovieAtRank 2 score
AddUser 1 Ali
AddUser 2 Sara
WatchMovie 1 3
WatchMovie 2 3
WatchMovie 1 3
MovieAtRank 1 views
MovieAtRank 2 views
MovieAtRank 5 views
CountInRange views 0 2
UndoWatch 1
MovieAtRank 1 views
PrintHistory 1
DeleteMovie 3
MovieAtRank 1 views
MovieAtRank 5 views
CountInRange views 0 2
```

### خروجی واقعی برنامه

```text
1: Inception - 8.8
3: Memento - 8.4
1: Interstellar - 0
5: Memento - 0
Count: 3
3: Memento - 8.4
4: Dunkirk - 7.8
5: Tenet - 7.5
Count: 3
1: Inception - 8.8
2: Interstellar - 8.6
3: Memento - 8.4
Count: 0
Error: invalid rank
Error: invalid range
Error: invalid metric
1: Tenet - 3
2: Interstellar - 0
5: Memento - 0
Count: 4
2: Interstellar - 0
3: Inception - 0
4: Dunkirk - 0
5: Memento - 0
id: 3, name: Tenet, category: SciFi, year: 2020, rating: 7.5, views: 3
1: Tenet - 3
1: Tenet (2020) - 7.5
1: Interstellar - 0
Error: invalid rank
Count: 4
1: Interstellar - 0
2: Inception - 0
3: Dunkirk - 0
4: Memento - 0
```

### توضیح خروجی

- `MovieAtRank 1 rating` برابر `Inception - 8.8` است؛ بالاترین rating.
- `MovieAtRank 3 rating` برابر `Memento - 8.4` است؛ رتبه‌ها: 8.8، 8.6، 8.4.
- `MovieAtRank 1 views` برابر `Interstellar - 0` است، چون همه‌ی views صفرند و id کوچک‌تر اول می‌آید.
- `CountInRange rating 7.5 8.4` سه فیلم با رتبه‌های ۳، ۴ و ۵ را نشان می‌دهد.
- `CountInRange rating 9.0 10.0` فقط `Count: 0` چاپ می‌کند.
- `MovieAtRank 9 rating` خطای `invalid rank` می‌دهد چون فقط ۵ فیلم داریم.
- `CountInRange rating 9 5` و `MovieAtRank 2 score` به‌ترتیب خطای `invalid range` و `invalid metric` می‌دهند.
- بعد از سه بار تماشای Tenet، مقدار views آن ۳ می‌شود؛ `MovieAtRank 1 views` مقدار `Tenet - 3` را برمی‌گرداند.
- `CountInRange views 0 2` چهار فیلم با views صفر را در رتبه‌های ۲ تا ۵ نشان می‌دهد؛ Tenet با views = 3 خارج از بازه است.
- `UndoWatch` فیلم Tenet را چاپ می‌کند، اما views همچنان ۳ می‌ماند؛ سپس `MovieAtRank 1 views` دوباره `Tenet - 3` است. این نشان می‌دهد UndoWatch کلید views را تغییر نمی‌دهد.
- بعد از `DeleteMovie 3`، فیلم Tenet از کاتالوگ و از هر دو درخت حذف می‌شود. اکنون فقط ۴ فیلم داریم، بنابراین `MovieAtRank 5 views` خطای `invalid rank` می‌دهد و `CountInRange views 0 2` چهار فیلم را با رتبه‌های ۱ تا ۴ چاپ می‌کند.

---

## ۶. نتیجه‌گیری

Augmented AVL تنها روشی از سه روش است که هم `MovieAtRank` و هم `CountInRange` را در `O(log n)` (برای شمارش) پاسخ می‌دهد، رتبه‌ی هر فیلم را در کل کاتالوگ می‌داند و با Add/Delete/تغییر views هم‌گام می‌ماند. مرتب‌سازی مجدد برای هر پرسش `O(n log n)` است و Heap برای بازه و رتبه ساختار مناسبی نیست. بنابراین انتخاب Augmented AVL هم از نظر زمان و هم از نظر تطابق با الگوی واقعی عملیات سیستم توجیه دارد.
