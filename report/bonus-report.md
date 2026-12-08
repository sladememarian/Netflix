<div dir="rtl">

# گزارش بخش امتیازی — Order-Statistics Queries

درس ساختمان داده — دکتر کوهزادی — پاییز ۱۴۰۵

---

## ۱. هدف

در کاتالوگ با `n` فیلم دو پرسش را بدون مرتب‌سازی مجدد پاسخ می‌دهیم:

- `MovieAtRank`: فیلم رتبه‌ی `k` بر اساس `rating` یا `views`
- `CountInRange`: تعداد و فهرست فیلم‌هایی که متریک‌شان در بازه‌ی `[low, high]` است

ساختار انتخاب‌شده **Augmented AVL** (Order-Statistics Tree) است. دو درخت جداگانه داریم: یکی با کلید `rating` و یکی با کلید `views`.

---

## ۲. ساختار پیاده‌سازی

فیلدهای هر گره: `key` (مقدار متریک)، `movieId` و اشاره‌گر به فیلم، `height`، `subtreeSize`، `left` و `right`.

`subtreeSize` بعد از هر Insert، Delete و Rotation دوباره محاسبه می‌شود:

<div dir="ltr">

```text
subtreeSize = 1 + size(left) + size(right)
```

</div>

**ترتیب درخت:** متریک نزولی و در تساوی، id صعودی؛ پس پیمایش in-order دقیقاً ترتیب رتبه‌بندی صورت پروژه است.

**کلیدهای تکراری:** در درخت `rating` طبق فرض صورت پروژه کلیدها یکتا هستند. اما در درخت `views` همه‌ی فیلم‌ها با `views = 0` شروع می‌کنند و کلید تکراری داریم. قاعده‌ی رتبه‌بندی می‌گوید در تساوی متریک، id کوچک‌تر رتبه‌ی بهتر دارد؛ بنابراین id **فقط برای شکستن تساوی** استفاده می‌شود و کلید اصلی همان متریک است.

---

## ۳. الگوریتم‌ها و پیچیدگی

**MovieAtRank:** در هر گره `size(left)` را می‌خوانیم:

- اگر `k <= size(left)`: به چپ می‌رویم.
- اگر `k == size(left) + 1`: همین گره جواب است.
- در غیر این صورت: به راست می‌رویم و `k` را به اندازه‌ی `size(left) + 1` کم می‌کنیم.

ارتفاع AVL از `O(log n)‎` است، پس این پرسش هم `O(log n)‎` است.

**CountInRange:** چون رتبه‌بندی نزولی است:

<div dir="ltr">

```text
count = countGreaterEqual(low) - countGreaterThan(high)
```

</div>

هر دو شمارش در ارتفاع درخت انجام می‌شوند، پس تعیین تعداد `O(log n)‎` است. چاپ اعضای بازه با پیمایش هرس‌شده `O(log n + m)‎` است (`m` تعداد اعضای بازه).

**هم‌گام ماندن با سیستم:**

- `AddMovie` و `DeleteMovie`: درج یا حذف در هر دو درخت، `O(log n)‎`.
- `WatchMovie`: حذف کلید قدیمی و درج کلید جدید در درخت views، `O(log n)‎`.
- `UndoWatch`: بدون تغییر، چون `views` کم نمی‌شود.

فضای هر درخت `O(n)‎` است.

---

## ۴. مقایسه با دو روش دیگر

| روش | MovieAtRank | CountInRange | به‌روزرسانی (Add / Delete / تغییر views) | Space | انتخاب | دلیل |
|---|---|---|---|---|---|---|
| Augmented AVL | `O(log n)‎` | `O(log n + m)‎` | `O(log n)‎` | `O(n)‎` | ✓ | هر دو پرسش را لگاریتمی پاسخ می‌دهد و با تغییرات سیستم هم‌گام می‌ماند. |
| Sort قبل از هر پرسش | `O(n log n)‎` | `O(n log n + m)‎` | `O(1)‎`، اما هر پرسش گران | `O(n)‎` | ✗ | هر پرسش کل فیلم‌ها را از نو مرتب می‌کند. |
| Heap + Extract | `O(n + k log n)‎` | `O(n)‎` با اسکن، یا `O(n log n)‎` با Extract | درج `O(log n)‎`، حذف دلخواه و تغییر کلید دشوار | `O(n)‎` | ✗ | Heap فقط بیشینه را در دسترس می‌گذارد. |

**چرا مرتب‌سازی قبل از هر پرسش مناسب نیست؟** در این سیستم Add و Delete و Watch زیاد رخ می‌دهند و پرسش‌ها تکرار می‌شوند. هر پرسش با ۱۰۰٬۰۰۰ فیلم یک مرتب‌سازی کامل `O(n log n)‎` می‌خواهد.

**چرا Heap + Extract برای CountInRange مشکل دارد؟** Heap فقط ریشه را به‌عنوان بیشینه تضمین می‌کند و ترتیب کامل ندارد:

- اسکن Heap همه‌ی `n` گره را می‌بیند: `O(n)‎`.
- Extract پی‌درپی تا رسیدن به `low` برای `low` کوچک تقریباً همه‌ی عناصر را بیرون می‌کشد: `O(n log n)‎`. این کار Heap را تخریب می‌کند و برای پرسش بعدی باید دوباره ساخته شود.
- Heap هیچ اطلاعاتی درباره‌ی تعداد عناصر بهتر از یک عنصر ندارد، پس رتبه‌ی هر فیلم در کل کاتالوگ قابل محاسبه نیست.

**نتیجه:** Augmented AVL تنها روشی است که رتبه، شمارش بازه و هم‌گامی با Add/Delete/Watch را هم‌زمان در زمان لگاریتمی فراهم می‌کند و با الگوی واقعی عملیات سیستم می‌خواند.

---

## ۵. خروجی تست‌ها

سناریوی کامل در `tests/scenarios/bonus_report.in` و `tests/scenarios/bonus_report.out` و تست‌های واحد در `tests/test_bonus.cpp` قرار دارند. خلاصه‌ی خروجی واقعی برنامه:

<div dir="ltr">

```text
> AddMovie 1 Interstellar SciFi 2014 8.6
> AddMovie 2 Inception SciFi 2010 8.8
> AddMovie 3 Tenet SciFi 2020 7.5
> AddMovie 4 Dunkirk War 2017 7.8
> AddMovie 5 Memento Thriller 2000 8.4

> MovieAtRank 1 rating
1: Inception - 8.8
> MovieAtRank 3 rating
3: Memento - 8.4
> MovieAtRank 1 views
1: Interstellar - 0

> CountInRange rating 7.5 8.4
Count: 3
3: Memento - 8.4
4: Dunkirk - 7.8
5: Tenet - 7.5
> CountInRange rating 8.4 8.8
Count: 3
1: Inception - 8.8
2: Interstellar - 8.6
3: Memento - 8.4
> CountInRange rating 9.0 10.0
Count: 0

> MovieAtRank 9 rating
Error: invalid rank
> CountInRange rating 9 5
Error: invalid range
> MovieAtRank 2 score
Error: invalid metric

> AddUser 1 Ali
> AddUser 2 Sara
> WatchMovie 1 3
> WatchMovie 2 3
> WatchMovie 1 3
> MovieAtRank 1 views
1: Tenet - 3
> CountInRange views 0 2
Count: 4
2: Interstellar - 0
3: Inception - 0
4: Dunkirk - 0
5: Memento - 0
> UndoWatch 1
id: 3, name: Tenet, category: SciFi, year: 2020, rating: 7.5, views: 3
> MovieAtRank 1 views
1: Tenet - 3
> DeleteMovie 3
> MovieAtRank 5 views
Error: invalid rank
> CountInRange views 0 2
Count: 4
1: Interstellar - 0
2: Inception - 0
3: Dunkirk - 0
4: Memento - 0
```

</div>

نکات این خروجی:

- بازه بسته است (`8.4 8.8` هر دو سر را شامل می‌شود) و عدد ابتدای هر خط **رتبه در کل کاتالوگ** است، نه در بازه.
- وقتی همه‌ی views صفرند، id کوچک‌تر رتبه‌ی بهتر دارد (`Interstellar` رتبه‌ی ۱).
- بعد از سه بار تماشا، Tenet با `views = 3` رتبه‌ی ۱ views را می‌گیرد و از بازه‌ی `0 2` بیرون می‌افتد؛ رتبه‌ی بقیه از ۲ شروع می‌شود.
- `UndoWatch` فیلم را از تاریخچه برمی‌دارد ولی `views` و کلید درخت تغییری نمی‌کنند.
- بعد از `DeleteMovie 3` فیلم از هر دو درخت حذف می‌شود؛ فقط ۴ فیلم می‌ماند، پس رتبه‌ی ۵ نامعتبر است و رتبه‌ها از ۱ تا ۴ هستند.

</div>
